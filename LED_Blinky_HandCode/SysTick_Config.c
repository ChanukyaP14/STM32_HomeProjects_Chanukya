#include<SysTick_Config.h>


void OneMs_Interrupt_Init(uint32_t Ticks)
{
    SysTick->LOAD &= ~(uint32_t(0x00FFFFFFUL)); // Clear before set
    SysTick->LOAD |= (Ticks - 1); // Load value to be set for 1 ms for 180 MHz clock

    SysTick->VAL = 0UL; // Clearing value register

    SysTick->CTRL |= (1UL << 2); // Select 180 MHz clock as main source
    SysTick->CTRL |= (1UL << 1); // Enable count down to zero as interrupt
    SysTick->CTRL |= (1UL); // Counter enable
}