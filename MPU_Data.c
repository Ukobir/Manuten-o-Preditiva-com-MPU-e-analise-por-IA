#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"

// Endereço do MPU6050
#define MPU_ADDR 0x68

// Registradores
#define REG_PWR_MGMT_1 0x6B
#define REG_ACCEL_XOUT_H 0x3B

// Configuração dos Pinos I2C (Verifique o pinout da sua BitDogLab)
// Geralmente I2C0 usa GP4 (SDA) e GP5 (SCL) ou GP0/GP1. 
// Ajuste conforme sua placa física.
#define I2C_PORT i2c0
#define PIN_SDA 0 
#define PIN_SCL 1

// --- CONFIGURAÇÕES Debug ---
#define BAUD_RATE 115200
#define UART_TX_PIN 16
#define UART_RX_PIN 17

// Função para inicializar o MPU6050
void mpu6050_init() {
    uint8_t buf[] = {REG_PWR_MGMT_1, 0x00}; // Acordar o sensor (bit sleep = 0)
    i2c_write_blocking(I2C_PORT, MPU_ADDR, buf, 2, false);
}

// Função para ler os dados brutos de aceleração
void mpu6050_read_accel(int16_t accel[3]) {
    uint8_t buffer[6];
    uint8_t val = REG_ACCEL_XOUT_H;
    
    // Envia o endereço do registrador inicial
    i2c_write_blocking(I2C_PORT, MPU_ADDR, &val, 1, true);
    // Lê 6 bytes (X_H, X_L, Y_H, Y_L, Z_H, Z_L)
    i2c_read_blocking(I2C_PORT, MPU_ADDR, buffer, 6, false);

    // Combina os bytes High e Low em inteiros de 16 bits
    accel[0] = (buffer[0] << 8) | buffer[1]; // Eixo X
    accel[1] = (buffer[2] << 8) | buffer[3]; // Eixo Y
    accel[2] = (buffer[4] << 8) | buffer[5]; // Eixo Z
}

int main() {
     // Configuração UART, I2C, LEDs
    stdio_uart_init_full(uart0, BAUD_RATE, UART_TX_PIN, UART_RX_PIN);
    
    // Inicialização do I2C a 400kHz
    i2c_init(I2C_PORT, 400 * 1000);
    gpio_set_function(PIN_SDA, GPIO_FUNC_I2C);
    gpio_set_function(PIN_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(PIN_SDA);
    gpio_pull_up(PIN_SCL);

    sleep_ms(2000); // Aguarda conexão serial
    printf("Iniciando MPU6050...\n");
    mpu6050_init();
    printf("MPU6050 Pronto. Formato: AX, AY, AZ\n");

    int16_t acceleration[3];

    // Loop de aquisição
    while (1) {
        mpu6050_read_accel(acceleration);

        // Imprime no formato CSV para fácil captura
        // Dados brutos são suficientes para treinamento, normalização pode ser feita no PC
        printf("%d,%d,%d\n", acceleration[0], acceleration[1], acceleration[2]);

        // Frequência de amostragem: ~50Hz (1000ms / 20ms)
        // É crucial manter essa frequência constante para séries temporais
        sleep_ms(20); 
    }

    return 0;
}