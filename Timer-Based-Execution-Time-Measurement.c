#include <stdint.h>
#include "stm32f0xx.h"

static const uint8_t digitMap[10] = { //common cathode => active-high
    0x3F,  // 0
    0x06,  // 1
    0x5B,  // 2
    0x4F,  // 3
    0x66,  // 4
    0x6D,  // 5
    0x7D,  // 6
    0x07,  // 7
    0x7F,  // 8
    0x6F   // 9
};

volatile uint8_t digits[4] = {7, 2, 4, 9};
volatile uint8_t currentDigit = 0;

void initDigits() {
    // digit segments (a-g)
    for (uint8_t i = 0 ; i < 7; i++) {
        GPIOA->MODER &= ~(3U << (i * 2));  // clear both mode bits
        GPIOA->MODER |=  (1U << (i * 2));  // set output mode
    }

    // CC (which digit)
    // use PB0, PB1, PB3, PB4 for CC
    GPIOB->MODER &= ~(3U << (0 * 2));  
    GPIOB->MODER |=  (1U << (0 * 2));

    GPIOB->MODER &= ~(3U << (1 * 2));  
    GPIOB->MODER |=  (1U << (1 * 2));

    GPIOB->MODER &= ~(3U << (3 * 2));  
    GPIOB->MODER |=  (1U << (3 * 2));

    GPIOB->MODER &= ~(3U << (4 * 2));  
    GPIOB->MODER |=  (1U << (4 * 2));
}

void displayDigit(uint8_t index) {
    GPIOA->BSRR = (0x7FU << 16);  // clear PA0-PA6 first
    GPIOA->BSRR = digitMap[digits[index]]; // set ON only the desired pattern
}

void clearDigits() {
    // turn off segments and each digit
    GPIOA->BSRR = (0x7FU << 16); 
    GPIOB->BSRR = (0x1BU << 16);
}


void TIM3_IRQHandler(void) {
    // check whether TIM3 generated an update interrupt
    if (TIM3->SR & TIM_SR_UIF) {
        TIM3->SR &= ~TIM_SR_UIF; // clear the interrupt flag
        
        clearDigits();
        displayDigit(currentDigit);

        switch(currentDigit) {
            // use PB0, PB1, PB3, PB4 for CC
            case 0: GPIOB->BSRR = (1U << 0); break;
            case 1: GPIOB->BSRR = (1U << 1); break;
            case 2: GPIOB->BSRR = (1U << 3); break;
            default: GPIOB->BSRR = (1U << 4); break;
        }
       
        currentDigit = (currentDigit + 1) % 4;
    }
}

volatile int32_t result = 0;
int32_t a = 1424;
int32_t b = 941;
int32_t c = -83749;
uint16_t ticks = 0;

int main(void) {
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    RCC->AHBENR |= RCC_AHBENR_GPIOBEN;

    initDigits();

    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
    TIM3->PSC = 7999;
    TIM3->ARR = 1; 
    TIM3->CNT = 0;
    TIM3->EGR = TIM_EGR_UG;
    TIM3->SR &= ~TIM_SR_UIF;
    TIM3->DIER |= TIM_DIER_UIE;
    NVIC_EnableIRQ(TIM3_IRQn);
    TIM3->CR1 |= TIM_CR1_CEN;

    RCC->APB1ENR |= RCC_APB1ENR_TIM6EN;
    TIM6->PSC = 0;
    TIM6->ARR = 0xFFFF; 
    TIM6->CNT = 0;
    TIM6->EGR = TIM_EGR_UG;
    TIM6->SR &= ~TIM_SR_UIF;
    TIM6->CR1 |= TIM_CR1_CEN; // start timer

    for(int i=0; i<1000; i++) {
        result=a*b/c;           // result=-16
    }

    // 7103 ticks, 1 tick = 125ns => 125*7103 = 887875 ns total time = 887.875 us 
    // 1000 iterations => 887.875/1000 = 0.887875 us per instruction

    TIM6->CR1 = 0; // stop timer

    ticks = TIM6->CNT;
    //ticks = ticks/10;   
    // drop potential last digit so it can fit in a 4 digit 7segment display

    while(1) {
        unsigned int dig3=ticks%10;
        unsigned int dig2=ticks/10%10;
        unsigned int dig1=ticks/100%10;
        unsigned int dig0=ticks/1000;

        digits[0]=dig0;
        digits[1]=dig1;
        digits[2]=dig2;
        digits[3]=dig3;
    }
}
