#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "bh1750.h"
#include "servo.h"
#include "inc/ssd1306.h"
#include "inc/ssd1306_fonts.h"

#define I2C_BUS i2c0
#define SDA_PIN 0
#define SCL_PIN 1

#define LED_BLUE     12
#define LED_GREEN    11
#define LED_RED      13
#define SERVO_GPIO   2

#define LOG_MAIN(fmt, ...) printf("[SYSTEM] " fmt "\n", ##__VA_ARGS__)

typedef struct { uint gpio_blue, gpio_green, gpio_red; } LED_Array;

static void LEDs_init(LED_Array *leds){
    gpio_init(leds->gpio_blue);   gpio_set_dir(leds->gpio_blue, GPIO_OUT);
    gpio_init(leds->gpio_green);  gpio_set_dir(leds->gpio_green, GPIO_OUT);
    gpio_init(leds->gpio_red);    gpio_set_dir(leds->gpio_red, GPIO_OUT);
}

static void LEDs_off(LED_Array *leds){
    gpio_put(leds->gpio_blue, 0);
    gpio_put(leds->gpio_green, 0);
    gpio_put(leds->gpio_red, 0);
}

static void LEDs_update(LED_Array *leds, uint16_t lum){
    LEDs_off(leds);
    if (lum < 500)        gpio_put(leds->gpio_blue, 1);
    else if (lum < 1500)  gpio_put(leds->gpio_green, 1);
    else                   gpio_put(leds->gpio_red, 1);
}

static void I2C_scan(i2c_inst_t *i2c){
    LOG_MAIN("Scanner I2C iniciado...");
    for(uint8_t addr=0x08; addr<0x78; addr++){
        if(i2c_write_blocking(i2c, addr, NULL, 0, false)>=0)
            printf("  -> dispositivo em 0x%02X\n", addr);
    }
    LOG_MAIN("Scanner I2C finalizado.");
}

static void Display_update(float lux, float angle){
    ssd1306_Fill(Black);
    ssd1306_SetCursor(0,0);
    ssd1306_WriteString("MONITOR L-S", Font_7x10, White);

    char buf1[32], buf2[32];
    ssd1306_SetCursor(0,12);
    snprintf(buf1,sizeof(buf1),"Lum: %.1f lux", lux);
    ssd1306_WriteString(buf1, Font_7x10, White);

    ssd1306_SetCursor(0,24);
    snprintf(buf2,sizeof(buf2),"Servo: %.0f deg", angle);
    ssd1306_WriteString(buf2, Font_7x10, White);

    ssd1306_UpdateScreen();
}

int main(){
    stdio_init_all();
    setvbuf(stdout,NULL,_IONBF,0);
    while(!stdio_usb_connected()) sleep_ms(100);

    LOG_MAIN("Sistema iniciado.");
    LOG_MAIN("I2C: SDA=%d, SCL=%d", SDA_PIN, SCL_PIN);

    i2c_init(I2C_BUS, 100000);
    gpio_set_function(SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(SDA_PIN);
    gpio_pull_up(SCL_PIN);

    I2C_scan(I2C_BUS);

    BH1750_Sensor sensor = BH1750_create(I2C_BUS, BH1750_DEFAULT_ADDR);
    if(!BH1750_init(&sensor)){
        LOG_MAIN("Falha em 0x%02X, tentando 0x%02X...", sensor.address, BH1750_ALT_ADDR);
        sensor.address = BH1750_ALT_ADDR;
        if(!BH1750_init(&sensor)) LOG_MAIN("ERRO: BH1750 não respondeu");
        else LOG_MAIN("BH1750 OK em 0x%02X (alt)", sensor.address);
    } else LOG_MAIN("BH1750 OK em 0x%02X", sensor.address);

    ssd1306_Init();
    ssd1306_Fill(Black);
    ssd1306_SetCursor(0,0);
    ssd1306_WriteString("OLED OK", Font_7x10, White);
    ssd1306_UpdateScreen();

    LED_Array leds = {LED_BLUE, LED_GREEN, LED_RED};
    LEDs_init(&leds);
    LEDs_off(&leds);

    ServoMotor servo;
    Servo_init(&servo, SERVO_GPIO);

    while(1){
        float lux = BH1750_read_lux(&sensor);
        float angle = -1.0f;

        if(lux >= 0.0f){
            uint16_t lum_val = (uint16_t)lux;
            LEDs_update(&leds, lum_val);
            angle = Servo_move_by_luminosity(&servo, lum_val);
        } else {
            LEDs_off(&leds);
        }

        Display_update(lux, angle);
        sleep_ms(500);
    }

    return 0;
}
