#include "stm32f0xx.h"

int main() {
    // enable GPIOA clock
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

    // configure PA8 as alternate-function output
    GPIOA->MODER &= ~(3U << (8U * 2U));
    GPIOA->MODER |=  (2U << (8U * 2U));

    // select AF0 for PA8 (MCO function)
    GPIOA->AFR[1] &= ~(0xFU << 0);

    // select SYSCLK as the MCO output
    RCC->CFGR &= ~RCC_CFGR_MCO;
    RCC->CFGR |= RCC_CFGR_MCO_SYSCLK;

    while (1) {
        // clock output runs independently
    }
}
