#include "stm32f0xx.h"
#include <stdint.h>

volatile uint32_t counter = 0;

void TIM3_IRQHandler(void) {
    // check whether TIM3 generated an update interrupt
    if (TIM3->SR & TIM_SR_UIF) {
        TIM3->SR &= ~TIM_SR_UIF; // clear the interrupt flag

        counter++;

        if (counter == 1) {
            GPIOA->BSRR = (1U << 0);  // LED ON
        }

        else if (counter == 2) {
            GPIOA->BSRR = (1U << (16U + 0U)); // LED OFF
            counter = 0;
        }
    }
}

int main(void) {
    // enable GPIOA peripheral clock 
    RCC->AHBENR |= (1U << 17);

    // configure PA0 as output
    GPIOA->MODER &= ~(3U << (0 * 2));  
    GPIOA->MODER |=  (1U << (0 * 2));

    // enable TIM3 clock
    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;

    // timer's counter increments each 1ms
    // counter resets and generates interrupt event every 500 ticks 
    // 500 x 1ms = 500ms 
    // interrupt occurs every 500ms

    TIM3->PSC = 7999;
    TIM3->ARR = 499; 

    // reset counter
    TIM3->CNT = 0;

    // load prescaler and generate update event
    TIM3->EGR = TIM_EGR_UG;

    // clear update flag
    TIM3->SR &= ~TIM_SR_UIF;

    // enable update interrupt
    TIM3->DIER |= TIM_DIER_UIE;

    // enable TIM3 interrupt in NVIC
    NVIC_EnableIRQ(TIM3_IRQn);

    // start timer
    TIM3->CR1 |= TIM_CR1_CEN;

    while(1) {
        // wait for interrupt
        __WFI();
    }
}
