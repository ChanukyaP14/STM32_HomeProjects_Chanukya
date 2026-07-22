#include<GPIO_Config.h>
#include<HW_Reg_Data.h>
#include<RCC_Config.h>

void Enable_GPIO_Clock(RCC_GPIO_Which GPIO_Which)
{
    RCC->AHB1ENR |= (1UL << GPIO_Which); //No need for clearing as we are only enabling 
}

void GPIO_OutputSet(GPIO_TypeDef* GPIOx, uint8_t Pin,  GPIO_Speed Speed, GPIO_OutputType Type)
{
    GPIOx->MODER &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOx->MODER |= OUTPUT_MODE << (2 * Pin);

    GPIOx->OSPEEDER &= ~(3UL << (2 * Pin)); 
    GPIOx->OSPEEDER |= (Speed << (2 * Pin));

    GPIOx->OTYPER &= ~(1UL << Pin); /*Clearing before setting*/
    GPIOx->OTYPER |= (Type << Pin);
}

void GPIO_InputSet(GPIO_TypeDef* GPIOx, uint8_t Pin, GPIO_Speed Speed, GPIO_PullMode Pull)
{
    GPIOx->MODER &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOx->MODER |= INPUT_MODE << (2 * Pin);

    GPIOx->OSPEEDER &= ~(3UL << (2 * Pin)); 
    GPIOx->OSPEEDER |= (Speed << (2 * Pin));

    GPIOx->PUPDR &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOx->PUPDR |= Pull << (2 * Pin);
}

void GPIO_DefaultSet(GPIO_TypeDef* GPIOx, uint8_t Pin)
{
    GPIOx->MODER &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOx->MODER |= ANALOG_MODE << (2 * Pin);

    GPIOx->OSPEEDER &= ~(3UL << (2 * Pin)); 
    GPIOx->OSPEEDER |= (LOW_SPEED << (2 * Pin));

    GPIOx->PUPDR &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOx->PUPDR |= NPUPD << (2 * Pin);
}

void GPIO_SetMode_I2C(GPIO_TypeDef* GPIOx, uint8_t Pin, GPIO_Speed Speed)
{
    GPIOx->MODER &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOx->MODER |= AF_MODE << (2 * Pin);

    GPIOx->OTYPER &= ~(1UL << Pin); /*Clearing before setting*/
    GPIOx->OTYPER |= (O_OPEN_DRAIN << Pin); 

    GPIOx->PUPDR &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOx->PUPDR |= PULL_UP << (2 * Pin);

    GPIOx->OSPEEDER &= ~(3UL << (2 * Pin));
    GPIOx->OSPEEDER |= (Speed << (2 * Pin));

    if (Pin < 8)
    {
        GPIOx->AFR[0] &= ~(0xFUL << (Pin * 4));
        GPIOx->AFR[0] |= ((uint32_t)(4UL) << (Pin * 4));
    }
    else
    {
        GPIOx->AFR[1] &= ~(0xFUL << ((Pin - 8) * 4));
        GPIOx->AFR[1] |= ((uint32_t)(4UL) << ((Pin - 8) * 4));
    }

}

void GPIO_Init(void)
{
    //Enable RCC for GPIOB
    Enable_GPIO_Clock(RCC_GPIOB); 
    
    // Enable input and output for desired ones
    GPIO_OutputSet(GPIOB,PB0,LOW_SPEED,O_PUSH_PULL);
    GPIO_OutputSet(GPIOB,PB1,LOW_SPEED,O_PUSH_PULL);

    GPIO_InputSet(GPIOB,PB2,LOW_SPEED,PULL_DOWN);
    
    GPIO_OutputSet(GPIOB,PB3,LOW_SPEED,O_PUSH_PULL);
    
    //Rest all GPIOB pins as default setting
    GPIO_DefaultSet(GPIOB,PB4);
    GPIO_DefaultSet(GPIOB,PB5);
    //GPIO_DefaultSet(GPIOB,PB6);
    //GPIO_DefaultSet(GPIOB,PB7);
    GPIO_DefaultSet(GPIOB,PB8);
    GPIO_DefaultSet(GPIOB,PB9);
    GPIO_DefaultSet(GPIOB,PB10);
    GPIO_DefaultSet(GPIOB,PB11);
    GPIO_DefaultSet(GPIOB,PB12);
    GPIO_DefaultSet(GPIOB,PB13);
    GPIO_DefaultSet(GPIOB,PB14);
    GPIO_DefaultSet(GPIOB,PB15);

}

