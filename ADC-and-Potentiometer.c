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

uint16_t ADC_Read() {
    // start measuring voltage on PA7
    ADC1->CR |= ADC_CR_ADSTART; 

    // wait for conversion to be done
    // EOC = end of conversion
    while (!(ADC1->ISR & ADC_ISR_EOC)); 

    // read result from data register
    return ADC1->DR;
}

int main(void) {
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    RCC->AHBENR |= RCC_AHBENR_GPIOBEN;

    initDigits();
    GPIOA->MODER |= (3U << (7 * 2)); // use PA7 as analog input

    // enable ADC peripheral clock
    RCC->APB2ENR |= RCC_APB2ENR_ADCEN; 

    // enable HSI14 clock for ADC (14 MHz)
    RCC->CR2 |= RCC_CR2_HSI14ON;

    ADC1->CFGR1 = 0; // 12-bit, single conversion, use default settings
    ADC1->SMPR = 7U; // longest sampling time

    // PA7 corresponds to ADC channel 7
    ADC1->CHSELR = ADC_CHSELR_CHSEL7;

    // calibrate ADC
    ADC1->CR |= ADC_CR_ADCAL;
    while (ADC1->CR & ADC_CR_ADCAL);

    // enable ADC
    ADC1->CR |= ADC_CR_ADEN;

    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
    TIM3->PSC = 7999;
    TIM3->ARR = 1; 
    TIM3->CNT = 0;
    TIM3->EGR = TIM_EGR_UG;
    TIM3->SR &= ~TIM_SR_UIF;
    TIM3->DIER |= TIM_DIER_UIE;
    NVIC_EnableIRQ(TIM3_IRQn);
    TIM3->CR1 |= TIM_CR1_CEN;

    while(1) {
        uint16_t value = ADC_Read();

        unsigned int dig3=value%10;
        unsigned int dig2=value/10%10;
        unsigned int dig1=value/100%10;
        unsigned int dig0=value/1000;

        digits[0]=dig0;
        digits[1]=dig1;
        digits[2]=dig2;
        digits[3]=dig3;
    }
}
