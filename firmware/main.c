#include "stm32f4xx.h"
#include "uart.h"
volatile uint32_t ms = 0;

void SysTick_Handler(void){ms++;}

int main(void) {
    // Horloges : port A (LED) et port C (bouton)
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOCEN;

    // PA5 en sortie. PC13 est deja une entree au demarrage.
    GPIOA->MODER &= ~(3u << 10);
    GPIOA->MODER |=  (1u << 10);

    SysTick_Config(SystemCoreClock / 1000);
    
    uint32_t last = 0;
    uint32_t last_print = 0;
    uart_init();        

    while (1) {
        if((GPIOC->IDR & (1u<<13)) == 0){
            if(ms - last >= 500){
                last  = ms;
                GPIOA->ODR ^= (1u<<5);
            }
        }
        else{
            if(ms - last >= 100){
                last  = ms;
                GPIOA->ODR ^= (1u<<5);
            }
        }
        if (ms - last_print >= 1000){
                uart_puts("Hello Adel\r\n");
                last_print = ms;
        }
        
    }
}