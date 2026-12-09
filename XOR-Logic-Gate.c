#include "stm32f0xx.h"
#include <stdint.h>

int main(void) {
    RCC->AHBENR |= (1U << 17); // enable GPIOA peripheral clock (AHBENR bit 17)

    // configure PA5 as output 
    // PA5 uses bits 10 and 11 (5 * 2).
    GPIOA->MODER &= ~(3U << (5 * 2));  
    GPIOA->MODER |=  (1U << (5 * 2));  

    // configure PA0 and PA1 as inputs
    GPIOA->MODER &= ~(3U << (0 * 2));
    GPIOA->MODER &= ~(3U << (1 * 2));

    // enable internal pull-up on PA0 and PA1 (PUPDR bits 01)
    GPIOA->PUPDR &= ~(3U << (0 * 2));  
    GPIOA->PUPDR |=  (1U << (0 * 2));  

    GPIOA->PUPDR &= ~(3U << (1 * 2));   
    GPIOA->PUPDR |=  (1U << (1 * 2));   

    while(1) {
        uint32_t inputs = GPIOA->IDR;

        uint32_t button1 = (inputs >> 0) & 1U;
        uint32_t button2 = (inputs >> 1) & 1U;

        if ((button1 ^ button2) != 0) {
            GPIOA->BSRR = (1U << 5);  // LED ON
        } else {
            GPIOA->BSRR = (1U << 16 + 5); // LED OFF
        }
    }
}
