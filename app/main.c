#include "stm32f4xx.h"
#include "clock.h"

int main(void) {
    clock_init_180mhz();

    // Enable GPIOA clock
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    (void)RCC->AHB1ENR; // Delay after an RCC peripheral clock enabling

    // R-M_W GPIOA PA5
    GPIOA->MODER &= ~(GPIO_MODER_MODE5_Msk); // Clear mode bits for PA5
    GPIOA->MODER |= GPIO_MODER_MODER5_0; // Set PA5 to output mode

    while (1) {
        GPIOA->BSRR = GPIO_BSRR_BS5; // Set PA5 high;
        for (volatile int i = 0; i < 4000000; i++) {
            __NOP(); // Delay
        }
        GPIOA->BSRR = GPIO_BSRR_BR5; // Set PA5 low;
        for (volatile int i = 0; i < 4000000; i++) {
            __NOP(); // Delay
        }
    }
}