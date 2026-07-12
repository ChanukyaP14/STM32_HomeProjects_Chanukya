#include<GPIO_Config.h>
#include<HW_Reg_Data.h>
#include<RCC_Config.h>

void GPIO_Init(void)
{
    //Enable RCC for GPIOB
    Enable_GPIO_Clock(RCC_GPIOB); 
    
    // Enable input and output for desired ones
    GPIO_OutputSet(PB0,LOW_SPEED,O_PUSH_PULL);
    GPIO_OutputSet(PB1,LOW_SPEED,O_PUSH_PULL);

    GPIO_InputSet(PB2,LOW_SPEED,PULL_DOWN);
    
    GPIO_OutputSet(PB3,LOW_SPEED,O_PUSH_PULL);
    
    //Rest all GPIOB pins as default setting
    GPIO_DefaultSet(PB4);
    GPIO_DefaultSet(PB5);
    GPIO_DefaultSet(PB6);
    GPIO_DefaultSet(PB7);
    GPIO_DefaultSet(PB8);
    GPIO_DefaultSet(PB9);
    GPIO_DefaultSet(PB10);
    GPIO_DefaultSet(PB11);
    GPIO_DefaultSet(PB12);
    GPIO_DefaultSet(PB13);
    GPIO_DefaultSet(PB14);
    GPIO_DefaultSet(PB15);

}