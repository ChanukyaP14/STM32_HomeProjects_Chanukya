#include<GPIO_Config.h>  // GPIO and timer types and pin names
#include<HW_Reg_Data.h>  // Base addresses
#include<RCC_Config.h>  // RCC registers for clock enables
#include <GPIO_Helper.h>  // Motor helper names (pin definitions)

void Enable_GPIO_Clock(RCC_GPIO_Which GPIO_Which)  // Switch on the clock for one GPIO port
{
    RCC->AHB1ENR |= (1UL << GPIO_Which); //No need for clearing as we are only enabling 
}

void Enable_TIM2() //Enable TIM2
{
    RCC->APB1ENR |= (1UL << 0);  // APB1ENR bit 0 enables TIM2
}
void Enable_TIM3() //Enable TIM3
{
    RCC->APB1ENR |= (1UL << 1);  // APB1ENR bit 1 enables TIM3
}
void Enable_TIM1() //Enable TIM1
{
    RCC->APB2ENR |= (1UL << 0);  // APB2ENR bit 0 enables TIM1
}
void TIM2_Config(void)  // Set up TIM2 as the motor 1 encoder counter
{
    Enable_TIM2();  // Clock on for TIM2
    /*Ensure interrupts are disabled (prevents unhandled IRQ hangs) */
    TIM2->DIER = 0;  // No timer interrupts
    /* Set SMS[2:0] = 011 (Encoder Mode 3 - 4x resolution) in SMCR (Bits 2:0) */
    TIM2->SMCR &= ~(7UL << 0);  // Clear the slave-mode bits (SMS)
    TIM2->SMCR |=  (3UL << 0);  // SMS = 011: encoder mode 3, counts both edges of both channels

    /* Set CC1S[1:0] = 01 (Bits 1:0) and CC2S[1:0] = 01 (Bits 9:8) in CCMR1 */
    TIM2->CCMR1 &= ~((3UL << 0) | (3UL << 8));  // Clear the channel 1 and 2 input selections
    TIM2->CCMR1 |=  ((1UL << 0) | (1UL << 8));  // Channel 1 and 2 are inputs on TI1 and TI2

    /* Clear Polarity bits in CCER (Bits 1, 3, 5, 7) for Non-Inverted Signal */
    TIM2->CCER &= ~((1UL << 1) | (1UL << 3) | (1UL << 5) | (1UL << 7));  // Clear polarity bits so signals are not inverted

    /* Set Prescaler to 0 (No clock division) */
    TIM2->PSC = 0;  // No prescaler

    /* Set Auto-Reload Register to Maximum 32-bit value */
    TIM2->ARR = 0xFFFFFFFF;  // Count up to the 32-bit maximum before wrapping

    /* Clear Initial Counter Value */
    TIM2->CNT = 0;  // Start the count at zero

    /* Enable Counter (Bit 0 CEN in CR1) */
    TIM2->CR1 |= (1UL << 0);  // Start counting (CEN = 1)
}

void TIM3_Config(void)  // Set up TIM3 as the motor 2 encoder counter
{
    /* 1. Enable Peripheral Clock First */
    Enable_TIM3();  // Clock on for TIM3

    /* 2. Disable counter during configuration */
    TIM3->CR1 &= ~(1UL << 0);  // Stop the counter while it is configured

    /* 3. Ensure interrupts are disabled (prevents unhandled IRQ hangs) */
    TIM3->DIER = 0;  // No timer interrupts

    /* 4. Set SMS[2:0] = 011 (Encoder Mode 3 - 4x resolution) in SMCR (Bits 2:0) */
    TIM3->SMCR &= ~(7UL << 0);  // Clear the slave-mode bits (SMS)
    TIM3->SMCR |=  (3UL << 0);  // SMS = 011: encoder mode 3, counts both edges of both channels

    /* 5. Set CC1S[1:0] = 01 (Bits 1:0) and CC2S[1:0] = 01 (Bits 9:8) in CCMR1 */
    TIM3->CCMR1 &= ~((3UL << 0) | (3UL << 8));  // Clear the channel 1 and 2 input selections
    TIM3->CCMR1 |=  ((1UL << 0) | (1UL << 8));  // Channel 1 and 2 are inputs on TI1 and TI2

    /* 6. Clear Polarity bits in CCER for CH1 (bits 1, 3) and CH2 (bits 5, 7) */
    TIM3->CCER &= ~((1UL << 1) | (1UL << 3) | (1UL << 5) | (1UL << 7));  // Clear polarity bits so signals are not inverted

    /* 7. Prescaler to 0 (No clock division) */
    TIM3->PSC = 0;  // No prescaler

    /* 8. Set Auto-Reload Register to 16-bit Maximum Value (65535) */
    TIM3->ARR = 0xFFFF;  // Count up to 65535 before wrapping

    /* 9. Reset Counter Value */
    TIM3->CNT = 0;  // Start the count at zero

    /* 10. Enable Counter (Bit 0 CEN in CR1) */
    TIM3->CR1 |= (1UL << 0);  // Start counting (CEN = 1)
}

void TIM1_Config(void)  // Set up TIM1 as the two-channel PWM generator for the motors
{
    /* 1. Enable Peripheral Clock First */
    Enable_TIM1();  // Clock on for TIM1

    /* 2. Disable counter during configuration */
    TIM1->CR1 &= ~(1UL << 0);  // Stop the counter while it is configured

    /* 3. Ensure interrupts are disabled (prevents unhandled IRQ hangs) */
    TIM1->DIER = 0;  // No timer interrupts

    
    TIM1->SMCR &= ~(7UL << 0);  // Slave mode off (SMS = 000)
    //TIM1->SMCR |=  (3UL << 0);


    //TIM1->CCMR1 &= ~((3UL << 0) | (3UL << 8));
    //TIM1->CCMR1 |=  ((1UL << 0) | (1UL << 8));
    TIM1->CCMR1 &= ~(3UL << 0); // CC1S to output
    TIM1->CCMR1 &= ~(3UL << 8);// CC2S to output
    TIM1->CCMR1 &= ~(7UL << 4);  // Clear OC1M bits
    TIM1->CCMR1 |=  (6UL << 4); // OC1M to PWM Mode 1
    TIM1->CCMR1 &= ~(7UL << 12);  // Clear OC2M bits
    TIM1->CCMR1 |=  (6UL << 12); // OC2M to PWM Mode 1
    TIM1->CCMR1 &= ~(1UL << 3);  // Clear OC1PE bit
    TIM1->CCMR1 |=  (1UL << 3); // OC1PE set
    TIM1->CCMR1 &= ~(1UL << 11);  // Clear OC2PE bit
    TIM1->CCMR1 |=  (1UL << 11); // OC2PE set

    /* 6. Clear Polarity bits in CCER for CH1 (bits 1, 3) and CH2 (bits 5, 7) */
    TIM1->CCER &= ~((1UL << 1) | (1UL << 3) | (1UL << 5) | (1UL << 7));  // Clear polarity bits so outputs are active high
    TIM1->CCER |= ((1UL << 0) | (1UL << 4));    // Setting CC1E and CC2E 

    /* 7. Prescaler to 0 (No clock division) */
    TIM1->PSC = 0;  // No prescaler, timer runs at 180 MHz

    /* 8. Set Auto-Reload Register to 16-bit Maximum Value (65535) */
    TIM1->ARR = 17999;  // ARR = 17999 gives 180 MHz / 18000 = 10 kHz PWM

    TIM1->CCR1 = 0UL;  // Channel 1 (PA8) duty starts at 0
    TIM1->CCR2 = 0UL;  // Channel 2 (PA9) duty starts at 0

    TIM1->CR1 &= ~(1UL << 7);  // Clear the ARPE bit
    TIM1->CR1 |=  (1UL << 7);       // Setting ARPE

    TIM1->BDTR &= ~(1UL << 15);  // Clear the MOE bit
    TIM1->BDTR |=  (1UL << 15);     // Setting MOE
    /* 9. Reset Counter Value */ 
    TIM1->EGR |= (1UL << 0);   // UG
    /* 10. Enable Counter (Bit 0 CEN in CR1) */
    TIM1->CR1 |= (1UL << 0);  // Start counting (CEN = 1)
}
void GPIO_EncoderSet(GPIO_TypeDef* GPIOx, uint8_t Pin, uint8_t AF_Num)  // Put a pin in alternate-function mode with a pull-up (for encoders)
{
    GPIOx->MODER &= ~(3UL << (2 * Pin));  // Clear this pin's two mode bits
    GPIOx->MODER |= (AF_MODE << (2 * Pin));  // Set mode to alternate function

    GPIOx->PUPDR &= ~(3UL << (2 * Pin));  // Clear this pin's two pull bits
    GPIOx->PUPDR |= (PULL_UP << (2 * Pin));  // Set a pull-up

    uint8_t afr_index = Pin / 8;  // Which AFR register: 0 for pins 0-7, 1 for pins 8-15
    uint8_t afr_shift = (Pin % 8) * 4;  // Bit position of this pin's 4-bit field

    GPIOx->AFR[afr_index] &= ~(15UL << afr_shift);  // Clear the 4-bit alternate-function field
    GPIOx->AFR[afr_index] |=  ((uint32_t)AF_Num << afr_shift);  // Write the alternate-function number
}

void GPIO_PWMSet(GPIO_TypeDef* GPIOx, uint8_t Pin, uint8_t AF_Num)  // Put a pin in alternate-function mode, fast, no pull (for PWM)
{
    GPIOx->MODER &= ~(3UL << (2 * Pin));  // Clear this pin's two mode bits
    GPIOx->MODER |= (AF_MODE << (2 * Pin));  // Set mode to alternate function

    GPIOx->OSPEEDER &= ~(3UL << (2 * Pin));  // Clear this pin's two speed bits
    GPIOx->OSPEEDER |= (FAST_SPEED << (2 * Pin));  // Set fast output speed

    GPIOx->PUPDR &= ~(3UL << (2 * Pin));          /* no pull */

    GPIOx->AFR[Pin / 8] &= ~(15UL << ((Pin % 8) * 4));  // Clear the 4-bit alternate-function field
    GPIOx->AFR[Pin / 8] |=  ((uint32_t)AF_Num << ((Pin % 8) * 4));  // Write the alternate-function number
}

void GPIO_OutputSet(GPIO_TypeDef* GPIOx, uint8_t Pin,  GPIO_Speed Speed, GPIO_OutputType Type)  // Configure a pin as a general output
{
    GPIOx->MODER &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOx->MODER |= OUTPUT_MODE << (2 * Pin);  // Set mode to output

    GPIOx->OSPEEDER &= ~(3UL << (2 * Pin));   // Clear this pin's two speed bits
    GPIOx->OSPEEDER |= (Speed << (2 * Pin));  // Set the output speed

    GPIOx->OTYPER &= ~(1UL << Pin); /*Clearing before setting*/
    GPIOx->OTYPER |= (Type << Pin);  // Set push-pull or open-drain
}

void GPIO_InputSet(GPIO_TypeDef* GPIOx, uint8_t Pin, GPIO_Speed Speed, GPIO_PullMode Pull)  // Configure a pin as a general input
{
    GPIOx->MODER &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOx->MODER |= INPUT_MODE << (2 * Pin);  // Set mode to input

    GPIOx->OSPEEDER &= ~(3UL << (2 * Pin));   // Clear this pin's two speed bits
    GPIOx->OSPEEDER |= (Speed << (2 * Pin));  // Set the speed

    GPIOx->PUPDR &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOx->PUPDR |= Pull << (2 * Pin);  // Set the pull-up or pull-down choice
}

void GPIO_DefaultSet(GPIO_TypeDef* GPIOx, uint8_t Pin)  // Put a pin in the lowest-power default (analog, no pull)
{
    GPIOx->MODER &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOx->MODER |= ANALOG_MODE << (2 * Pin);  // Set mode to analog

    GPIOx->OSPEEDER &= ~(3UL << (2 * Pin));   // Clear this pin's two speed bits
    GPIOx->OSPEEDER |= (LOW_SPEED << (2 * Pin));  // Set low speed

    GPIOx->PUPDR &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOx->PUPDR |= NPUPD << (2 * Pin);  // No pull-up or pull-down
}

void GPIO_SetMode_I2C(GPIO_TypeDef* GPIOx, uint8_t Pin, GPIO_Speed Speed)  // Configure a pin for I2C (open-drain with pull-up, AF4)
{
    GPIOx->MODER &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOx->MODER |= AF_MODE << (2 * Pin);  // Set mode to alternate function

    GPIOx->OTYPER &= ~(1UL << Pin); /*Clearing before setting*/
    GPIOx->OTYPER |= (O_OPEN_DRAIN << Pin);   // Open-drain output, as I2C requires

    GPIOx->PUPDR &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOx->PUPDR |= PULL_UP << (2 * Pin);  // Set a pull-up

    GPIOx->OSPEEDER &= ~(3UL << (2 * Pin));  // Clear this pin's two speed bits
    GPIOx->OSPEEDER |= (Speed << (2 * Pin));  // Set the output speed

    if (Pin < 8)  // Pins 0-7 use the low alternate-function register
    {
        GPIOx->AFR[0] &= ~(0xFUL << (Pin * 4));  // Clear the 4-bit alternate-function field
        GPIOx->AFR[0] |= ((uint32_t)(4UL) << (Pin * 4));  // Select AF4 (I2C)
    }
    else  // Pins 8-15 use the high alternate-function register
    {
        GPIOx->AFR[1] &= ~(0xFUL << ((Pin - 8) * 4));  // Clear the 4-bit alternate-function field
        GPIOx->AFR[1] |= ((uint32_t)(4UL) << ((Pin - 8) * 4));  // Select AF4 (I2C)
    }

}

void GPIO_Init(void)  // Set up every pin and timer the robot uses
{
    //Enable RCC for GPIOB
    Enable_GPIO_Clock(RCC_GPIOB);   // Clock on for GPIOB
    Enable_GPIO_Clock(RCC_GPIOA);  // Clock on for GPIOA
    Enable_GPIO_Clock(RCC_GPIOC);  // Clock on for GPIOC
    
    /* Motor 1: TIM2 -> PA0, PA1 (AF1) */
        GPIO_EncoderSet(GPIOA, PA0, 1);  // PA0 as TIM2 channel 1 (encoder 1 signal)
        GPIO_EncoderSet(GPIOA, PA1, 1);  // PA1 as TIM2 channel 2 (encoder 1 signal)
        TIM2_Config();  // Set up the TIM2 encoder counter

    /* Motor 2: TIM3 -> PA6, PA7 (AF2) */
        GPIO_EncoderSet(GPIOA, PA6, 2);  // PA6 as TIM3 channel 1 (encoder 2 signal)
        GPIO_EncoderSet(GPIOA, PA7, 2);  // PA7 as TIM3 channel 2 (encoder 2 signal)
        TIM3_Config();  // Set up the TIM3 encoder counter


    TIM1_Config(); //Enable TIM1
    GPIO_PWMSet(GPIOA, PA8, 1);   // PA8 as TIM1 channel 1 PWM (motor 1 enable)
    GPIO_PWMSet(GPIOA, PA9, 1);  // PA9 as TIM1 channel 2 PWM (motor 2 enable)
    //Rest all GPIOB pins as default setting
    GPIO_DefaultSet(GPIOB,PB0);  // PB0 to the low-power default
    GPIO_DefaultSet(GPIOB,PB1);  // PB1 to the low-power default
    GPIO_DefaultSet(GPIOB,PB2);  // PB2 to the low-power default
    GPIO_DefaultSet(GPIOB,PB3);  // PB3 to the low-power default
    GPIO_DefaultSet(GPIOB,PB4);  // PB4 to the low-power default
    GPIO_DefaultSet(GPIOB,PB5);  // PB5 to the low-power default

    //GPIO_DefaultSet(GPIOB,PB6);
    //GPIO_DefaultSet(GPIOB,PB7);
    GPIO_DefaultSet(GPIOB,PB8);  // PB8 to the low-power default
    GPIO_DefaultSet(GPIOB,PB9);  // PB9 to the low-power default
    GPIO_DefaultSet(GPIOB,PB10);  // PB10 to the low-power default
    GPIO_DefaultSet(GPIOB,PB11);  // PB11 to the low-power default
    GPIO_DefaultSet(GPIOB,PB12);  // PB12 to the low-power default
    GPIO_DefaultSet(GPIOB,PB13);  // PB13 to the low-power default
    GPIO_DefaultSet(GPIOB,PB14);  // PB14 to the low-power default
    GPIO_DefaultSet(GPIOB,PB15);  // PB15 to the low-power default

    /* L298N direction pins */
    GPIO_OutputSet(GPIOC, M1_IN1, LOW_SPEED, O_PUSH_PULL);  // PC7 (motor 1 IN1) as push-pull output
    GPIO_OutputSet(GPIOC, M1_IN2, LOW_SPEED, O_PUSH_PULL);  // PC8 (motor 1 IN2) as push-pull output
    GPIO_OutputSet(GPIOC, M2_IN3, LOW_SPEED, O_PUSH_PULL);  // PC9 (motor 2 IN3) as push-pull output
    GPIO_OutputSet(GPIOC, M2_IN4, LOW_SPEED, O_PUSH_PULL);  // PC5 (motor 2 IN4) as push-pull output

    GPIOC->BSRR = (1UL << (PC7 + 16UL)) | (1UL << (PC8 + 16UL)) | (1UL << (PC9 + 16UL)) | (1UL << (PC5 + 16UL)); // Making sure all are 0 at init, no garbage values

}

