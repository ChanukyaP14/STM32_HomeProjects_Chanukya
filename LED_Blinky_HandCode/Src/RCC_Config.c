#include<GPIO_Config.h>  // GPIO types
#include<HW_Reg_Data.h>  // Base addresses
#include<RCC_Config.h>  // RCC and FLASH register structs

#define SYSCLK_PLLM 8  // PLL input divider M = 8
#define SYSCLK_PLLN 360  // PLL multiplier N = 360
#define SYSCLK_PLLP 0 // 0 for divide by 2, 1 for divide by 4, 2 for divide by 6 and 3 for divide by 8
#define RCC_AHB_HPRE 0 // 180 MHz for AHB (0xxx)
#define RCC_APB1_PPRE1 5 // 45 Mhz for APB1 (101)
#define RCC_APB2_PPRE2 4 // 90 MHz for APB2 (100)

void SysClck_Cfg(uint16_t M, uint16_t N, uint8_t P)  // Set up the PLL and switch the system clock to it
{
    //Step 1: Turning on HSE Oscillator
    RCC->CR |= (1UL << 16); //HSEON

    //Step 2: PLL should know which clock source to use
    RCC->PLLCFGR |= (1UL << 22); //PLLSRC
    //Set PLL speed configuration for system clock - 180 MHz
    RCC->PLLCFGR &= ~((uint32_t)63UL); //Clear the 6 bits of PLLM before setting
    RCC->PLLCFGR |= ((uint32_t)M);  // Write M into PLLM (bits 5:0)

    RCC->PLLCFGR &= ~((uint32_t)511UL << 6); //Clear the 9 bits of PLLN before setting
    RCC->PLLCFGR |= ((uint32_t)N << 6);  // Write N into PLLN (bits 14:6)

    RCC->PLLCFGR &= ~((uint32_t)3UL << 16); //Clear the 2 bits of PLLP before setting
    RCC->PLLCFGR |= ((uint32_t)P << 16);  // Write P into PLLP (bits 17:16)

    //Step 3: Division lines of sub buses
    RCC->CFGR &= ~(15UL << 4);  // Clear the AHB prescaler bits (HPRE)
    RCC->CFGR |= (RCC_AHB_HPRE << 4);//HPRE for AHB Prescaler
    RCC->CFGR &= ~(7UL << 10);  // Clear the APB1 prescaler bits (PPRE1)
    RCC->CFGR |= (RCC_APB1_PPRE1 << 10); //PPRE1 for APB1 Prescaler
    RCC->CFGR &= ~(7UL << 13);  // Clear the APB2 prescaler bits (PPRE2)
    RCC->CFGR |= (RCC_APB2_PPRE2 << 13); //PPRE2 for APB2 Prescaler

    //Step 4: Flash memory latency
    FLASH->ACR &= ~(15UL);   // Clear the flash latency bits
    FLASH->ACR |= 5UL; // 5 wait cycles
    FLASH->ACR |= (1UL << 8); // PRFTEN - Prefetch enabled
    FLASH->ACR |= (1UL << 9); // ICEN - Instruction cache enabled
    FLASH->ACR |= (1UL << 10); // DCEN - Data cache enabled
    
    //Step 5: Turn On PLL switch
    RCC->CR |= (1UL << 24); // Enable PLL
    while (!((RCC->CR & (1UL << 25)) >> 25)) {}; //Polling until PLL enable acknowledgement is received

    RCC->CFGR &= ~(3UL);  // Clear the system clock switch bits (SW)
    RCC->CFGR |= 2UL;  // Select PLL as System Clock (SW = 10)
    while (((RCC->CFGR & (3UL << 2)) >> 2) != 2UL) {}; // Polling until acknowledgement is received
}

void RCC_Init (void)  // Top-level clock setup
{
    SysClck_Cfg(SYSCLK_PLLM, SYSCLK_PLLN, SYSCLK_PLLP);  // Apply the M, N and P values defined above
}