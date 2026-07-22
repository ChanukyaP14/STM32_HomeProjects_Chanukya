#include <RCC_Config.h>
#include <SysTick_Config.h>
#include <GPIO_Config.h>
#include <GPIO_Helper.h>
#include<Comm_Config.h>
#include<Comm_Helper.h>

// Dummy boot entry point the startup script is searching for
void SystemInit(void)
{

}

uint8_t Cnt = 0;
int main(void)
{
    /* Initialise everything and get things ready bruvvv*/
    RCC_Init(); 					//Initialie clock and configure system clock
    OneMs_Interrupt_Init(TICKS); 	// 1 ms interrupt
    GPIO_Init(); 					// Initialise GPIOs
	Comm_Init(); 					// Initialise comms
    USARTx_Write_Str(USART2, "\r\n--- Shuru ho gya haiii ---\r\n");
	Enable_I2C1();

    USARTx_Write_Str(USART2, "Initializing MPU6050...\r\n");

    // Wake up MPU6050 (default comes up in sleep mode)
    MPU6050_Write_Reg(MPU6050_ADDR, MPU6050_PWR_MGMT_1, 0x00);

    // Verify connection by reading WHO_AM_I register
    uint8_t who_am_i = MPU6050_Read_Reg(MPU6050_ADDR, MPU6050_WHO_AM_I);

    if (who_am_i == 0x68)
    {
        USARTx_Write_Str(USART2, "MPU6050 Connected Successfully! ID: 0x68\r\n");
    }
    else
    {
        USARTx_Write_Str(USART2, "MPU6050 Communication Failed!\r\n");
    }
    /* Loop function - Do whatever you want yo!*/
    while(1)
    {
		USARTx_Write_Str(USART2, "\r\n--- Wapas aaya hu bhai ---\r\n");
		Cnt++;
		USARTx_Write_Char(USART2, Cnt);
        if(GPIO_Read(GPIOB,PB2))
	  {
		GPIO_Write(GPIOB,PB0,true);
		Delay_msec(50);
		GPIO_Write(GPIOB,PB1,true);
		Delay_msec(50);
		GPIO_Write(GPIOB,PB3,true);
		Delay_msec(100);
		GPIO_Write(GPIOB,PB0,false);
		Delay_msec(50);
		GPIO_Write(GPIOB,PB1,false);
		Delay_msec(50);
		GPIO_Write(GPIOB,PB3,false);
		Delay_msec(100);
	  }
	  else
	  {
		GPIO_Write(GPIOB,PB0,true);
		GPIO_Write(GPIOB,PB1,true);
		GPIO_Write(GPIOB,PB3,true);
		Delay_msec(500);
		GPIO_Write(GPIOB,PB0,false);
		GPIO_Write(GPIOB,PB1,false);
		GPIO_Write(GPIOB,PB3,false);
		Delay_msec(500);
	  }
    }
}
