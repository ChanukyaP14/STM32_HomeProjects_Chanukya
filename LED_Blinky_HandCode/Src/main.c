#include <RCC_Config.h>
#include <SysTick_Config.h>
#include <GPIO_Config.h>
#include <GPIO_Helper.h>

// Dummy boot entry point the startup script is searching for
void SystemInit(void)
{

}

int main(void)
{
    /* Initialise everything and get things ready bruvvv*/
    RCC_Init(); //Initialie clock and configure system clock
    OneMs_Interrupt_Init(TICKS); // 1 ms interrupt
    GPIO_Init(); // Initialise GPIOs
    
    /* Loop function - Do whatever you want yo!*/
    while(1)
    {
        if(GPIO_Read(PB2))
	  {
		GPIO_Write(PB0,true);
		GPIO_Write(PB1,true);
		GPIO_Write(PB3,true);
		Delay_msec(100);
		GPIO_Write(PB0,false);
		GPIO_Write(PB1,false);
		GPIO_Write(PB3,false);
		Delay_msec(100);
	  }
	  else
	  {
		GPIO_Write(PB0,true);
		GPIO_Write(PB1,true);
		GPIO_Write(PB3,true);
		Delay_msec(500);
		GPIO_Write(PB0,false);
		GPIO_Write(PB1,false);
		GPIO_Write(PB3,false);
		Delay_msec(500);
	  }
    }
}