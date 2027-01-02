#include "stm32f4xx.h"
#include "uart.h"


void uart_init(void){
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;

    GPIOA->MODER &= ~(3u<<4);
    GPIOA->MODER |= (2u<<4);
    
    GPIOA->AFR[0] &= ~(0xFu<<8);
    GPIOA->AFR[0] |= (7u<<8);
    
    USART2->BRR = 139;
    USART2->CR1 |= USART_CR1_TE;
    USART2->CR1 |= USART_CR1_UE;

}

void uart_putc(const char c){
    while(1){
        if((USART2->SR & USART_SR_TXE) > 0){
            USART2->DR = c;
            return;
        }
    }

}

void uart_puts(const char* s){
    int index = 0;
    while(s[index] != '\0'){
        uart_putc(s[index]);
        index++;
    }

}