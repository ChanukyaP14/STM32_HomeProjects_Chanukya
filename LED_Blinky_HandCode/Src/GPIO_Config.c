#include<GPIO_Config.h>
#include<HW_Reg_Data.h>
#include<RCC_Config.h>
#include <GPIO_Helper.h>

void Enable_GPIO_Clock(RCC_GPIO_Which GPIO_Which)
{
    RCC->AHB1ENR |= (1UL << GPIO_Which); //No need for clearing as we are only enabling 
}

void Enable_TIM2() //Enable TIM2
{
    RCC->APB1ENR |= (1UL << 0);
}
void Enable_TIM3() //Enable TIM3
{
    RCC->APB1ENR |= (1UL << 1);
}
void Enable_TIM1() //Enable TIM1
{
    RCC->APB2ENR |= (1UL << 0);
}
void TIM2_Config(void)
{
    Enable_TIM2();
    /*Ensure interrupts are disabled (prevents unhandled IRQ hangs) */
    TIM2->DIER = 0;
    /* Set SMS[2:0] = 011 (Encoder Mode 3 - 4x resolution) in SMCR (Bits 2:0) */
    TIM2->SMCR &= ~(7UL << 0);
    TIM2->SMCR |=  (3UL << 0);

    /* Set CC1S[1:0] = 01 (Bits 1:0) and CC2S[1:0] = 01 (Bits 9:8) in CCMR1 */
    TIM2->CCMR1 &= ~((3UL << 0) | (3UL << 8));
    TIM2->CCMR1 |=  ((1UL << 0) | (1UL << 8));

    /* Clear Polarity bits in CCER (Bits 1, 3, 5, 7) for Non-Inverted Signal */
    TIM2->CCER &= ~((1UL << 1) | (1UL << 3) | (1UL << 5) | (1UL << 7));

    /* Set Prescaler to 0 (No clock division) */
    TIM2->PSC = 0;

    /* Set Auto-Reload Register to Maximum 32-bit value */
    TIM2->ARR = 0xFFFFFFFF;

    /* Clear Initial Counter Value */
    TIM2->CNT = 0;

    /* Enable Counter (Bit 0 CEN in CR1) */
    TIM2->CR1 |= (1UL << 0);
}

void TIM3_Config(void)
{
    /* 1. Enable Peripheral Clock First */
    Enable_TIM3();

    /* 2. Disable counter during configuration */
    TIM3->CR1 &= ~(1UL << 0);

    /* 3. Ensure interrupts are disabled (prevents unhandled IRQ hangs) */
    TIM3->DIER = 0;

    /* 4. Set SMS[2:0] = 011 (Encoder Mode 3 - 4x resolution) in SMCR (Bits 2:0) */
    TIM3->SMCR &= ~(7UL << 0);
    TIM3->SMCR |=  (3UL << 0);

    /* 5. Set CC1S[1:0] = 01 (Bits 1:0) and CC2S[1:0] = 01 (Bits 9:8) in CCMR1 */
    TIM3->CCMR1 &= ~((3UL << 0) | (3UL << 8));
    TIM3->CCMR1 |=  ((1UL << 0) | (1UL << 8));

    /* 6. Clear Polarity bits in CCER for CH1 (bits 1, 3) and CH2 (bits 5, 7) */
    TIM3->CCER &= ~((1UL << 1) | (1UL << 3) | (1UL << 5) | (1UL << 7));

    /* 7. Prescaler to 0 (No clock division) */
    TIM3->PSC = 0;

    /* 8. Set Auto-Reload Register to 16-bit Maximum Value (65535) */
    TIM3->ARR = 0xFFFF;

    /* 9. Reset Counter Value */
    TIM3->CNT = 0;

    /* 10. Enable Counter (Bit 0 CEN in CR1) */
    TIM3->CR1 |= (1UL << 0);
}

void TIM1_Config(void)
{
    /* 1. Enable Peripheral Clock First */
    Enable_TIM1();

    /* 2. Disable counter during configuration */
    TIM1->CR1 &= ~(1UL << 0);

    /* 3. Ensure interrupts are disabled (prevents unhandled IRQ hangs) */
    TIM1->DIER = 0;

    
    TIM1->SMCR &= ~(7UL << 0);
    //TIM1->SMCR |=  (3UL << 0);


    //TIM1->CCMR1 &= ~((3UL << 0) | (3UL << 8));
    //TIM1->CCMR1 |=  ((1UL << 0) | (1UL << 8));
    TIM1->CCMR1 &= ~(3UL << 0); // CC1S to output
    TIM1->CCMR1 &= ~(3UL << 8);// CC2S to output
    TIM1->CCMR1 &= ~(7UL << 4);
    TIM1->CCMR1 |=  (6UL << 4); // OC1M to PWM Mode 1
    TIM1->CCMR1 &= ~(7UL << 12);
    TIM1->CCMR1 |=  (6UL << 12); // OC2M to PWM Mode 1
    TIM1->CCMR1 &= ~(1UL << 3);
    TIM1->CCMR1 |=  (1UL << 3); // OC1PE set
    TIM1->CCMR1 &= ~(1UL << 11);
    TIM1->CCMR1 |=  (1UL << 11); // OC2PE set

    /* 6. Clear Polarity bits in CCER for CH1 (bits 1, 3) and CH2 (bits 5, 7) */
    TIM1->CCER &= ~((1UL << 1) | (1UL << 3) | (1UL << 5) | (1UL << 7));
    TIM1->CCER |= ((1UL << 0) | (1UL << 4));    // Setting CC1E and CC2E 

    /* 7. Prescaler to 0 (No clock division) */
    TIM1->PSC = 0;

    /* 8. Set Auto-Reload Register to 16-bit Maximum Value (65535) */
    TIM1->ARR = 17999;

    TIM1->CCR1 = 0UL;
    TIM1->CCR2 = 0UL;

    TIM1->CR1 &= ~(1UL << 7);
    TIM1->CR1 |=  (1UL << 7);       // Setting ARPE

    TIM1->BDTR &= ~(1UL << 15);
    TIM1->BDTR |=  (1UL << 15);     // Setting MOE
    /* 9. Reset Counter Value */ 
    TIM1->EGR |= (1UL << 0);   // UG
    /* 10. Enable Counter (Bit 0 CEN in CR1) */
    TIM1->CR1 |= (1UL << 0);
}
void GPIO_EncoderSet(GPIO_TypeDef* GPIOx, uint8_t Pin, uint8_t AF_Num)
{
    GPIOx->MODER &= ~(3UL << (2 * Pin));
    GPIOx->MODER |= (AF_MODE << (2 * Pin));

    GPIOx->PUPDR &= ~(3UL << (2 * Pin));
    GPIOx->PUPDR |= (PULL_UP << (2 * Pin));

    uint8_t afr_index = Pin / 8;
    uint8_t afr_shift = (Pin % 8) * 4;

    GPIOx->AFR[afr_index] &= ~(15UL << afr_shift);
    GPIOx->AFR[afr_index] |=  ((uint32_t)AF_Num << afr_shift);
}

void GPIO_PWMSet(GPIO_TypeDef* GPIOx, uint8_t Pin, uint8_t AF_Num)
{
    GPIOx->MODER &= ~(3UL << (2 * Pin));
    GPIOx->MODER |= (AF_MODE << (2 * Pin));

    GPIOx->OSPEEDER &= ~(3UL << (2 * Pin));
    GPIOx->OSPEEDER |= (FAST_SPEED << (2 * Pin));

    GPIOx->PUPDR &= ~(3UL << (2 * Pin));          /* no pull */

    GPIOx->AFR[Pin / 8] &= ~(15UL << ((Pin % 8) * 4));
    GPIOx->AFR[Pin / 8] |=  ((uint32_t)AF_Num << ((Pin % 8) * 4));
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
    Enable_GPIO_Clock(RCC_GPIOA);
    Enable_GPIO_Clock(RCC_GPIOC);
    
    /* Motor 1: TIM2 -> PA0, PA1 (AF1) */
        GPIO_EncoderSet(GPIOA, PA0, 1);
        GPIO_EncoderSet(GPIOA, PA1, 1);
        TIM2_Config();

    /* Motor 2: TIM3 -> PA6, PA7 (AF2) */
        GPIO_EncoderSet(GPIOA, PA6, 2);
        GPIO_EncoderSet(GPIOA, PA7, 2);
        TIM3_Config();


    TIM1_Config(); //Enable TIM1
    GPIO_PWMSet(GPIOA, PA8, 1); 
    GPIO_PWMSet(GPIOA, PA9, 1);
    //Rest all GPIOB pins as default setting
    GPIO_DefaultSet(GPIOB,PB0);
    GPIO_DefaultSet(GPIOB,PB1);
    GPIO_DefaultSet(GPIOB,PB2);
    GPIO_DefaultSet(GPIOB,PB3);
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

    /* L298N direction pins */
    GPIO_OutputSet(GPIOC, M1_IN1, LOW_SPEED, O_PUSH_PULL);
    GPIO_OutputSet(GPIOC, M1_IN2, LOW_SPEED, O_PUSH_PULL);
    GPIO_OutputSet(GPIOC, M2_IN3, LOW_SPEED, O_PUSH_PULL);
    GPIO_OutputSet(GPIOC, M2_IN4, LOW_SPEED, O_PUSH_PULL);

    GPIOC->BSRR = (1UL << (PC7 + 16UL)) | (1UL << (PC8 + 16UL)) | (1UL << (PC9 + 16UL)) | (1UL << (PC5 + 16UL)); // Making sure all are 0 at init, no garbage values

}

