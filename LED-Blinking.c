#include "stm32f0xx.h"

void delay(volatile uint32_t count) {
    while (count--) {
        __NOP();
    }
}

int main(void) {
    // enable GPIOC clock
    RCC->AHBENR |= RCC_AHBENR_GPIOCEN;

    // configure PC13 as output
    GPIOC->MODER &= ~(3U << (13 * 2));
    GPIOC->MODER |=  (1U << (13 * 2));

    while (1) {
        // toggle LED
        GPIOC->ODR ^= (1U << 13);

        // wait
        delay(500000);
    }
}
