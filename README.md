# 🌞 Leitor de Luminosidade com BH1750 e Controle de Servo Motor
## 📌 Descrição

Este projeto utiliza o Raspberry Pi Pico W para medir a intensidade luminosa do ambiente com o sensor BH1750 (I²C).
Com base na luminosidade, o sistema:

Aciona LEDs (azul, verde e vermelho) para indicar a faixa de luz.

Move um servo motor de acordo com a intensidade detectada.

Exibe as informações em tempo real em um display OLED SSD1306.

O objetivo é demonstrar a integração de sensores, atuadores e display em um sistema embarcado.

# 🛠️ Componentes Utilizados

Raspberry Pi Pico W

Sensor de luminosidade BH1750 (endereços I²C 0x23 / 0x5C)

Servo motor SG90 (PWM)

Display OLED SSD1306 (I²C)

LEDs RGB individuais (azul, verde, vermelho)

Jumpers e protoboard

# 🔌 Ligações (Pinout)

Componente	GPIO Pico W

SDA (I²C)	GPIO 0

SCL (I²C)	GPIO 1

Servo (PWM)	GPIO 2

LED Azul	GPIO 12

LED Verde	GPIO 11

LED Vermelho	GPIO 13

# ⚙️ Estrutura do Código

bh1750.h / bh1750.c → Biblioteca para leitura de luminosidade via I²C.

servo.h / servo.c → Controle do servo motor via PWM.

main.c → Programa principal que integra todos os módulos (BH1750, servo, LEDs e OLED).

inc/ssd1306.* → Biblioteca para controle do display OLED.

# 🚦 Lógica de Funcionamento

O BH1750 mede a luminosidade em lux.

O sistema aciona LEDs conforme a faixa:

Azul (< 500 lux): ambiente escuro → servo em 0°.

Verde (500 – 2000 lux): ambiente moderado → servo oscila lentamente em torno de 90°.

Vermelho (≥ 2000 lux): ambiente claro → servo mantém último ângulo.

O OLED exibe:

Valor de luminosidade em lux.

Ângulo atual do servo.

#📺 Exemplo de Saída no OLED
MONITOR L-S
Lum: 820.5 lux
Servo:  90 deg

# ▶️ Como Compilar e Executar

Clone este repositório:

git clone https://github.com/ThalesFortes/ENGINE-MOVING-FOR-BRIGHTNESS.git


Configure o SDK do Raspberry Pi Pico.

Compile o projeto com CMake.

Transfira o arquivo .uf2 gerado para o Pico W.

# 🚀 Possíveis Aplicações

Automação residencial.

Controle de iluminação inteligente.

Monitoramento de ambientes internos.

Projetos educacionais de sistemas embarcados.

# 📄 Licença

Este projeto é distribuído sob a licença MIT. Sinta-se livre para utilizar e modificar.