#include<GPIO_Config.h>
#include<HW_Reg_Data.h>
#include<RCC_Config.h>

void Enable_GPIO_Clock(RCC_GPIO_Which GPIO_Which)
{
    RCC->AHB1ENR |= (1UL << GPIO_Which); //No need for clearing as we are only enabling 
}

void GPIO_OutputSet(uint8_t Pin,  GPIO_Speed Speed, GPIO_OutputType Type)
{
    GPIOB->MODER &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOB->MODER |= OUTPUT_MODE << (2 * Pin);

    GPIOB->OSPEEDER &= ~(3UL << (2 * Pin)); 
    GPIOB->OSPEEDER |= (Speed << (2 * Pin));

    GPIOB->OTYPER &= ~(1UL << Pin); /*Clearing before setting*/
    GPIOB->OTYPER |= (Type << Pin);
}

void GPIO_InputSet(uint8_t Pin, GPIO_Speed Speed, GPIO_PullMode Pull)
{
    GPIOB->MODER &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOB->MODER |= INPUT_MODE << (2 * Pin);

    GPIOB->OSPEEDER &= ~(3UL << (2 * Pin)); 
    GPIOB->OSPEEDER |= (Speed << (2 * Pin));

    GPIOB->PUPDR &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOB->PUPDR |= Pull << (2 * Pin);
}

void GPIO_DefaultSet(uint8_t Pin)
{
    GPIOB->MODER &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOB->MODER |= ANALOG_MODE << (2 * Pin);

    GPIOB->OSPEEDER &= ~(3UL << (2 * Pin)); 
    GPIOB->OSPEEDER |= (LOW_SPEED << (2 * Pin));

    GPIOB->PUPDR &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOB->PUPDR |= NPUPD << (2 * Pin);
}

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

