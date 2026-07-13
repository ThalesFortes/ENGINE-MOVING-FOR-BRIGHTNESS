# 🌞 Monitor de Luminosidade com Servo Reativo (BH1750 + SG90)

> Projeto de estudo em sistemas embarcados com Raspberry Pi Pico: ler a luz do ambiente com um sensor **BH1750** e reagir a ela movendo um **servo motor**, acendendo **LEDs** por faixa de luz e exibindo tudo num **display OLED**.

![Linguagem](https://img.shields.io/badge/C-94.7%25-blue)
![Plataforma](https://img.shields.io/badge/Raspberry%20Pi-Pico-c51a4a)
![SDK](https://img.shields.io/badge/Pico%20SDK-1.5.1-green)
![Status](https://img.shields.io/badge/tipo-projeto%20de%20estudo-orange)

---

## 📌 Sobre o Projeto

Este é um projeto de estudo criado para praticar a integração de **sensor + atuador + display** em um sistema embarcado usando o **Raspberry Pi Pico** e o SDK oficial em C.

O funcionamento é um laço simples e contínuo:

1. O sensor **BH1750** mede a luminosidade do ambiente (em lux) via I²C.
2. Conforme a faixa de luz, o firmware acende um **LED** (azul/verde/vermelho).
3. O **servo motor** se move de acordo com a intensidade de luz.
4. O **display OLED SSD1306** mostra a leitura em lux e o ângulo atual do servo.

O foco aqui é didático: exercitar leitura I²C, geração de sinal PWM para servo, controle de GPIO e escrita em display — tudo organizado em pequenos *drivers* separados.

---

## 🛠️ Componentes Utilizados

| Componente | Função |
| ---------- | ------ |
| **Raspberry Pi Pico** | Microcontrolador que executa o firmware (não usa Wi-Fi; funciona também na Pico W) |
| **BH1750** | Sensor de luminosidade digital I²C (endereços `0x23` ou `0x5C`) |
| **Servo motor SG90** | Atuador controlado por PWM (50 Hz) |
| **Display OLED SSD1306** | Interface visual I²C (128×64) |
| **LEDs (azul, verde, vermelho)** | Indicação da faixa de luminosidade |
| Protoboard e jumpers | Montagem |

---

## 🔌 Ligações (Pinout)

O BH1750 e o OLED compartilham o mesmo barramento **I²C0** (SDA/SCL).

| Sinal | GPIO | Observação |
| ----- | ---- | ---------- |
| I²C SDA | **GP0** | Barramento `i2c0`, 100 kHz (BH1750 + OLED) |
| I²C SCL | **GP1** | |
| Servo (PWM) | **GP2** | Sinal de 50 Hz para o SG90 |
| LED Verde | **GP11** | |
| LED Azul | **GP12** | |
| LED Vermelho | **GP13** | |

> O firmware habilita os *pull-ups* internos nos pinos de I²C e roda um **scanner I²C** no boot, imprimindo no terminal os endereços encontrados — útil para conferir a fiação.

---

## ⚙️ Estrutura do Código

```
.
├── main.c              # Laço principal: integra sensor, LEDs, servo e OLED
├── bh1750.c / .h       # Driver do sensor de luminosidade (I²C)
├── servo.c / .h        # Driver do servo motor (PWM)
├── inc/
│   └── ssd1306.*       # Biblioteca do display OLED (+ fontes e bitmaps)
├── CMakeLists.txt      # Configuração de build (Pico SDK)
└── pico_sdk_import.cmake
```

Responsabilidade de cada módulo:

- **`bh1750`** — inicializa o sensor, dispara medição em alta resolução e converte a leitura bruta em lux (`lux = raw / 1.2`). Suporta os dois endereços I²C, com *fallback* automático.
- **`servo`** — configura o PWM (clock dividido para 50 Hz, período de 20 ms), converte ângulo em largura de pulso (0,5–2,5 ms → 0°–180°) e implementa o movimento em função da luz.
- **`main`** — orquestra tudo: inicializa periféricos, roda o laço de leitura/atuação a cada 500 ms e atualiza o display.

---

## 🚦 Lógica de Funcionamento

A cada ciclo (~500 ms) o sistema lê a luminosidade e reage.

### LEDs (faixa de luz)

| Luminosidade | LED aceso |
| ------------ | --------- |
| `< 500 lux` | 🔵 Azul (ambiente escuro) |
| `500 – 1499 lux` | 🟢 Verde (ambiente moderado) |
| `≥ 1500 lux` | 🔴 Vermelho (ambiente claro) |

### Servo motor (reação ao ambiente)

| Luminosidade | Comportamento do servo |
| ------------ | ---------------------- |
| `< 500 lux` | Vai para **0°** |
| `500 – 1999 lux` | **Oscila suavemente** em torno de 90° (±15°, passo de 1°), voltando a 90° |
| `≥ 2000 lux` | **Mantém** o último ângulo |

> Se a leitura do sensor falhar, o valor de lux retorna negativo, os LEDs são apagados e o ciclo segue sem mover o servo.

### Exemplo de saída no OLED

```
MONITOR L-S
Lum: 820.5 lux
Servo: 90 deg
```

---

## ▶️ Como Compilar e Gravar

O projeto usa o **Raspberry Pi Pico SDK (1.5.1)**. A forma mais simples é usar a extensão **Raspberry Pi Pico** no VS Code.

1. **Clone o repositório:**

   ```bash
   git clone https://github.com/ThalesFortes/ENGINE-MOVING-FOR-BRIGHTNESS.git
   ```

2. **Configure o Pico SDK** (via extensão do VS Code ou variável `PICO_SDK_PATH`).

3. **Compile** com CMake/Ninja (ou pelo botão *Build* da extensão). O binário `.uf2` é gerado na pasta de build.

4. **Grave na placa:**
   - Segure **BOOTSEL** e conecte a Pico ao PC via USB.
   - Ela aparece como um disco removível.
   - Arraste o arquivo **`.uf2`** para dentro dele.
   - A placa reinicia e começa a rodar o firmware.

> A saída de log (`printf`) sai pela **USB serial**. O programa aguarda a conexão serial antes de iniciar, então abra o monitor serial para ver o boot, o scanner I²C e as leituras.

---

## 📚 O que este projeto exercita

- Comunicação **I²C** com múltiplos dispositivos no mesmo barramento.
- Geração de **PWM** para controle de servo motor.
- Conversão de leitura de sensor em unidade física (lux).
- Controle de **GPIO** e organização de código em *drivers* reutilizáveis.
- Escrita em **display OLED** em tempo real.

## 🚀 Possíveis Evoluções

- Suavizar a resposta do servo mapeando o ângulo de forma proporcional à luz (em vez de faixas fixas).
- Filtrar/suavizar a leitura de lux (média móvel) para reduzir oscilação.
- Alinhar os limiares de LED e de servo (hoje usam cortes diferentes).
- Adicionar histerese para evitar troca rápida de estado perto dos limites.

---

*Projeto desenvolvido para fins de estudo em sistemas embarcados.*
