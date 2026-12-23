#include<SysTick_Config.h>  // SysTick register struct and declarations
volatile uint32_t msCounter = 0;  // Milliseconds since boot, bumped by the SysTick interrupt

void OneMs_Interrupt_Init(uint32_t Ticks)  // Start SysTick to interrupt once per millisecond
{
    SysTick->LOAD &= ~((uint32_t)(0x00FFFFFFUL)); // Clear before set
    SysTick->LOAD |= (Ticks - 1); // Load value to be set for 1 ms for 180 MHz clock

    SysTick->VAL = 0UL; // Clearing value register

    SysTick->CTRL |= (1UL << 2); // Select 180 MHz clock as main source
    SysTick->CTRL |= (1UL << 1); // Enable count down to zero as interrupt
    SysTick->CTRL |= (1UL); // Counter enable
}

void SysTick_Handler(void)  // Runs every 1 ms from the SysTick interrupt
{
    msCounter++;  // Count one more millisecond
}

void Delay_msec(uint32_t ms)  // Busy-wait for a number of milliseconds
{
    uint32_t start = msCounter;  // Remember when the wait began
    
    // Hold execution here until the system ticker ticks forward by the requested amount
    while ((msCounter - start) < ms)  // Loop until enough ms have passed (works across counter wrap)
    {
        // Wait for the interrupt to increment msCounter
    }
}