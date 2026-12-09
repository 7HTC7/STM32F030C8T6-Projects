#include "stm32f0xx.h"

int main(void) {
    RCC->AHBENR |= (1U << 17); // enable GPIOA peripheral clock (AHBENR bit 17)

    // MODER bits:
    // 00 = input
    // 01 = output
    // 10 = alternate function
    // 11 = analog

    // configure PA5 as output 
    // PA5 uses bits 10 and 11 (5 * 2).
    GPIOA->MODER &= ~(3U << (5 * 2));  // clear both mode bits
    GPIOA->MODER |=  (1U << (5 * 2));  // set output mode

    // configure PA0 as input
    GPIOA->MODER &= ~(3U << (0 * 2));

    // PUPDR (pull up pull down register) bits:
    // 00   undefined if undriven
    // 01	pull-up
    // 10	pull-down
    // 11	reserved

    // enable internal pull-up on PA0 (PUPDR bits 01)
    GPIOA->PUPDR &= ~(3U << (0 * 2));   // clear bits
    GPIOA->PUPDR |=  (1U << (0 * 2));   // activate pull-up

    // IDR (input data register) bits:
    // 0   pin reads LOW
    // 1   pin reads HIGH

    // BSRR (bit set reset register) bits:
    // BS bits: 0-15 (HIGH)
    // BR bits: 16-31 (LOW)
    // PA5 set: GPIOA->BSRR = (1U << 5);
    // PA5 reset: GPIOA->BSRR = (1U << 16 + 5);

    while (1) {
        // IDR = read (PA0 = button)
        // BSRR = write (PA5 = LED)

        if ((GPIOA->IDR & 1U) == 0) {
            GPIOA->BSRR = (1U << 5); // LED ON  
        } else {
            GPIOA->BSRR = (1U << (5 + 16)); // LED OFF
        }
    }
}
