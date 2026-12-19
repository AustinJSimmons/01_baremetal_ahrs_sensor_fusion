#include "clock.h"
#include "stm32f4xx.h"

/**
 * @brief Initializes the system clock to 180 MHz (over-drive mode).
 */
void clock_init_180mhz(void) {
    // Enable PWR clock and configure voltage scaling
    RCC->APB1ENR |= RCC_APB1ENR_PWREN; 
    (void)RCC->APB1ENR; 
    PWR->CR |= PWR_CR_VOS; 
    
    // Enable 8 MHZ HSE in bypass mode
    RCC->CR |= RCC_CR_HSEBYP;
    RCC->CR |= RCC_CR_HSEON;
    while (!(RCC->CR & RCC_CR_HSERDY)) {
        __NOP();
    }

    // Configure PLL for 180 MHz
    // f(VCO clock) = f(PLL clock input) * (PLLN / PLLM)
    // f(PLL clock output) = f(VCO clock) / PLLP
    // f(USB OTG FS, SDIO and RNG clock output) = f(VCO clock) / PLLQ
    RCC->PLLCFGR = (4U << RCC_PLLCFGR_PLLM_Pos) |
                    (180U << RCC_PLLCFGR_PLLN_Pos) |
                    (0U << RCC_PLLCFGR_PLLP_Pos) |
                    (RCC_PLLCFGR_PLLSRC_HSE) |
                    (8U << RCC_PLLCFGR_PLLQ_Pos) |
                    (2U << RCC_PLLCFGR_PLLR_Pos);

    // Enable PLL
    RCC->CR |= RCC_CR_PLLON;
    while (!(RCC->CR & RCC_CR_PLLRDY)) {
        __NOP();
    }

    // Activate Over-drive mode
    PWR->CR |= PWR_CR_ODEN;
    while (!(PWR->CSR & PWR_CSR_ODRDY)) {
        __NOP();
    }
    PWR->CR |= PWR_CR_ODSWEN;
    while (!(PWR->CSR & PWR_CSR_ODSWRDY)) {
        __NOP();
    }

    // Configure Flash Wait States and ART Caches
    FLASH->ACR = (FLASH->ACR & ~FLASH_ACR_LATENCY) | FLASH_ACR_LATENCY_5WS | FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN;
    (void)FLASH->ACR;

    // Set AHB and APB prescalers
    RCC->CFGR = (RCC->CFGR & ~(RCC_CFGR_HPRE_Msk | RCC_CFGR_PPRE1_Msk | RCC_CFGR_PPRE2_Msk)) |
                (RCC_CFGR_HPRE_DIV1) |
                (RCC_CFGR_PPRE1_DIV4) |
                (RCC_CFGR_PPRE2_DIV2);

    // Wait for PLL lock and switch system clock to PLL
    while (!(RCC->CR & RCC_CR_PLLRDY)) {
        __NOP();
    }
    RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_SW_Msk) | RCC_CFGR_SW_PLL;
    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL) {
        __NOP();
    }

    SystemCoreClockUpdate(); // Update SystemCoreClock variable
}