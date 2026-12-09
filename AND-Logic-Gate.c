#include "stm32f0xx.h"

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

    while (1) {
        if ((GPIOA->IDR & 3U) == 0) { 
            GPIOA->BSRR = (1U << 5); // LED ON  
        } else {
            GPIOA->BSRR = (1U << (5 + 16)); // LED OFF
        }
    }
}
