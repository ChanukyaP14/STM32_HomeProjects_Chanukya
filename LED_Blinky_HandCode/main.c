#include <RCC_Config.h>
#include <SysTick_Config.h>
#include <GPIO_Config.h>

int main(void)
{
    /* Initialise everything and get things ready bruvvv*/
    RCC_Init(); //Initialie clock and configure system clock
    OneMs_Interrupt_Init(TICKS); // 1 ms interrupt
    GPIO_Init(); // Initialise GPIOs
    
    /* Loop function - Do whatever you want yo!*/
    while(1)
    {
        
    }
}