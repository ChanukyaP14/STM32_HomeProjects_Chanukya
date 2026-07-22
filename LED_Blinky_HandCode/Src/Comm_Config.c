#include<Comm_Config.h>
#include<GPIO_Config.h>
#include<RCC_Config.h>

#define USART_BAUD_HIGH 1
#define USART_BAUD_LOW 0
#define USART_PARITY_YES 1
#define USART_PARITY_NO 0
#define USART_STOP_ONE_BIT 0
#define USART_STOP_HALF_BIT 1
#define USART_STOP_TWO_BIT 2
#define USART_STOP_ONEHALF_BIT 3

void Comm_Init(void)
{
    Enable_GPIO_Clock(RCC_GPIOA);
    Enable_USART2(USART_BAUD_HIGH, USART_PARITY_NO, USART_STOP_ONE_BIT);
}

void Enable_USART2(bool BaudRate, bool Parity, uint8_t StopBits)
{
    RCC->APB1ENR |= (1UL << 17); //Enable USART2
    
    GPIOA->MODER &= ~(3UL << 4);
    GPIOA->MODER |= (2UL << 4); // Pin 2 to AF mode 
    GPIOA->MODER &= ~(3UL << 6);
    GPIOA->MODER |= (2UL << 6); // Pin 3 to AF mode

    GPIOA->AFR[0] &= ~((15UL << 8) | (15UL << 12));
    GPIOA->AFR[0] |= ((7UL << 8) | (7UL << 12)); // AF7 for USART2 for pin 2 and pin 3

    USART2->CR1 |= ((1UL << 2) | (1UL << 3));
    USART2->CR1 &= ~((1UL << 9) | (1UL << 10) | (1UL << 12)); // Clear PS, PCE, and M first
    if (Parity)
    {
        USART2->CR1 |= (1UL << 10); // Enable parity (PCE)
    } // Config of USART2

    USART2->CR2 &= ~(3UL << 12);
    USART2->CR2 |= (StopBits << 12); //No of Stop bits

    if(BaudRate) // If 115200 is the baudrate
    {
        USART2->BRR = 0UL;
        USART2->BRR |= (24UL << 4);  // Mantissa
        USART2->BRR |= (7UL);      // Fraction
    }
    else // If 9600 is the baudrate
    {
        USART2->BRR = 0UL;
        USART2->BRR |= (293UL << 4);  // Mantissa
        USART2->BRR |= (0UL);      // Fraction
    }

    USART2->CR1 |= (1UL << 13); // Enable USART2
}

void Enable_I2C1(void)
{
    RCC->AHB1ENR |= (1UL << 1);  // Enable GPIOB clock  even if done already
    RCC->APB1ENR |= (1UL << 21); // Enable I2C1 clock

    GPIO_SetMode_I2C(GPIOB, PB6, FAST_SPEED);
    GPIO_SetMode_I2C(GPIOB, PB7, FAST_SPEED);

    // 3. I2C Peripheral Configuration Sequence
    I2C1->CR1 &= ~(1UL << 0); // Disable Peripheral during setup (PE = 0)

    // Set APB1 Clock Frequency: 45 MHz -> FREQ field = 45 (0x2D)
    I2C1->CR2 &= ~(0x3FUL);
    I2C1->CR2 |= (45UL & 0x3FUL);

    // Set Clock Control Register (CCR) for Standard Mode (100 kHz)
    // CCR = 45 MHz / (2 * 100 kHz) = 225 = 0x0E1
    I2C1->CCR = 225UL;

    // Set TRISE Register: (1000ns * 45 MHz) + 1 = 46 = 0x2E
    I2C1->TRISE = 46UL;

    // Enable Peripheral (PE = 1)
    I2C1->CR1 |= (1UL << 0);
}
