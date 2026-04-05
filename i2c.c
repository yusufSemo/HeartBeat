#include "stm32f4xx.h"

void gpio_i2c1_pb8_pb9_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;

    GPIOB->MODER &= ~((3u<<(8*2)) | (3u<<(9*2)));
    GPIOB->MODER |=  ((2u<<(8*2)) | (2u<<(9*2)));

    GPIOB->AFR[1] &= ~((0xFu<<0) | (0xFu<<4));
    GPIOB->AFR[1] |=  ((4u<<0) | (4u<<4));

    GPIOB->OTYPER |= (1u << 8) | (1u << 9);

    GPIOB->PUPDR &= ~((3u<<(8*2)) | (3u<<(9*2)));
    GPIOB->PUPDR |=  ((1u<<(8*2)) | (1u<<(9*2)));

    GPIOB->OSPEEDR |= (3u<<(8*2)) | (3u<<(9*2));
}

void i2c1_init_100k_16mhz(void)
{
    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;

    RCC->APB1RSTR |= RCC_APB1RSTR_I2C1RST;
    RCC->APB1RSTR &= ~RCC_APB1RSTR_I2C1RST;

    I2C1->CR1 = 0;
    I2C1->CR2 = 16;

    I2C1->CCR = 80;
    I2C1->TRISE = 17;

    I2C1->CR1 |= I2C_CR1_PE;
}