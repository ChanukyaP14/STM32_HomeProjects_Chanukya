#include<GPIO_Config.h>
#include<HW_Reg_Data.h>
#include<RCC_Config.h>

#define SYSCLK_PLLM 8
#define SYSCLK_PLLN 360
#define SYSCLK_PLLP 0 // 0 for divide by 2, 1 for divide by 4, 2 for divide by 6 and 3 for divide by 8
#define RCC_AHB_HPRE 0 // 180 MHz for AHB (0xxx)
#define RCC_APB1_PPRE1 5 // 45 Mhz for APB1 (101)
#define RCC_APB2_PPRE2 4 // 90 MHz for APB2 (100)

void SysClck_Cfg(uint16_t M, uint16_t N, uint8_t P)
{
    //Step 1: Turning on HSE Oscillator
    RCC->CR |= (1UL << 16); //HSEON

    //Step 2: PLL should know which clock source to use
    RCC->PLLCFGR |= (1UL << 22); //PLLSRC
    //Set PLL speed configuration for system clock - 180 MHz
    RCC->PLLCFGR &= ~((uint32_t)63UL); //Clear the 6 bits of PLLM before setting
    RCC->PLLCFGR |= ((uint32_t)M);

    RCC->PLLCFGR &= ~((uint32_t)511UL << 6); //Clear the 9 bits of PLLN before setting
    RCC->PLLCFGR |= ((uint32_t)N << 6);

    RCC->PLLCFGR &= ~((uint32_t)3UL << 16); //Clear the 2 bits of PLLP before setting
    RCC->PLLCFGR |= ((uint32_t)P << 16);

    //Step 3: Division lines of sub buses
    RCC->CFGR &= ~(15UL << 4);
    RCC->CFGR |= (RCC_AHB_HPRE << 4);//HPRE for AHB Prescaler
    RCC->CFGR &= ~(7UL << 10);
    RCC->CFGR |= (RCC_APB1_PPRE1 << 10); //PPRE1 for APB1 Prescaler
    RCC->CFGR &= ~(7UL << 13);
    RCC->CFGR |= (RCC_APB2_PPRE2 << 13); //PPRE2 for APB2 Prescaler

    //Step 4: Flash memory latency - TBD
    //Step 5: Turn On PLL switch - TBD
}

void RCC_Init (void)
{
    SysClck_Cfg(SYSCLK_PLLM, SYSCLK_PLLN, SYSCLK_PLLP);
}