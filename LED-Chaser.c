#include "stm32f0xx.h"

int main(void) {
    RCC->AHBENR |= (1U << 17); // enable GPIOA peripheral clock (AHBENR bit 17)

    // configure PA0 - PA7 as outputs
    for(unsigned int i = 0; i <= 7; i++) {
        GPIOA->MODER &= ~(3U << (i * 2));  
        GPIOA->MODER |=  (1U << (i * 2)); 
    }

    // configure PA8 as input
    GPIOA->MODER &= ~(3U << (8 * 2));

    // enable internal pull-up on PA8
    GPIOA->PUPDR &= ~(3U << (8 * 2));  
    GPIOA->PUPDR |=  (1U << (8 * 2));  

    GPIOA->BSRR = (1U << 0); // LED0 initially ON

    unsigned int counter = 0;
    unsigned int prevState = 1;
    unsigned int currentState = 1;

    while(1) {
        currentState = GPIOA->IDR;

        if (((currentState & (1U << 8)) == 0) && (prevState & (1U << 8)) != 0) {  // go to next LED when button is pressed
            if (counter == 7) counter = 0;
            else counter++;
            GPIOA->BSRR = (0xFF << 16);   // turn OFF all other LEDs
            GPIOA->BSRR = (1U << counter);  // LED ON

        } 

        prevState = currentState;
    }
}
