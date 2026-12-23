#include<Comm_Config.h>  // USART and I2C register structs and function declarations
#include<GPIO_Config.h>  // GPIO types and pin helpers
#include<RCC_Config.h>  // RCC registers for clock enables

#define USART_BAUD_HIGH 1  // Baud choice: 115200
#define USART_BAUD_LOW 0  // Baud choice: 9600
#define USART_PARITY_YES 1  // Parity on
#define USART_PARITY_NO 0  // Parity off
#define USART_STOP_ONE_BIT 0  // 1 stop bit
#define USART_STOP_HALF_BIT 1  // 0.5 stop bit
#define USART_STOP_TWO_BIT 2  // 2 stop bits
#define USART_STOP_ONEHALF_BIT 3  // 1.5 stop bits

void Comm_Init(void)  // Set up the serial link used for printing
{
    Enable_GPIO_Clock(RCC_GPIOA);  // Clock on GPIOA (USART2 pins PA2/PA3)
    Enable_USART2(USART_BAUD_HIGH, USART_PARITY_NO, USART_STOP_ONE_BIT);  // USART2 at 115200, no parity, 1 stop bit
}

void Enable_USART2(bool BaudRate, bool Parity, uint8_t StopBits)  // Configure USART2 registers
{
    RCC->APB1ENR |= (1UL << 17); //Enable USART2
    
    GPIOA->MODER &= ~(3UL << 4);  // Clear PA2 mode bits
    GPIOA->MODER |= (2UL << 4); // Pin 2 to AF mode 
    GPIOA->MODER &= ~(3UL << 6);  // Clear PA3 mode bits
    GPIOA->MODER |= (2UL << 6); // Pin 3 to AF mode

    GPIOA->AFR[0] &= ~((15UL << 8) | (15UL << 12));  // Clear the alternate-function bits for PA2 and PA3
    GPIOA->AFR[0] |= ((7UL << 8) | (7UL << 12)); // AF7 for USART2 for pin 2 and pin 3

    USART2->CR1 |= ((1UL << 2) | (1UL << 3));  // Set RE (bit 2) and TE (bit 3) to receive and transmit
    USART2->CR1 &= ~((1UL << 9) | (1UL << 10) | (1UL << 12)); // Clear PS, PCE, and M first
    if (Parity)  // Only if parity was asked for
    {
        USART2->CR1 |= (1UL << 10); // Enable parity (PCE)
    } // Config of USART2

    USART2->CR2 &= ~(3UL << 12);  // Clear the stop-bit field (CR2 bits 13:12)
    USART2->CR2 |= (StopBits << 12); //No of Stop bits

    if(BaudRate) // If 115200 is the baudrate
    {
        USART2->BRR = 0UL;  // Start the baud register from zero
        USART2->BRR |= (24UL << 4);  // Mantissa
        USART2->BRR |= (7UL);      // Fraction
    }
    else // If 9600 is the baudrate
    {
        USART2->BRR = 0UL;  // Start the baud register from zero
        USART2->BRR |= (293UL << 4);  // Mantissa
        USART2->BRR |= (0UL);      // Fraction
    }

    USART2->CR1 |= (1UL << 13); // Enable USART2
}

void Enable_I2C1(void)  // Set up I2C1 on PB6/PB7 at 100 kHz
{
    RCC->AHB1ENR |= (1UL << 1);  // Enable GPIOB clock  even if done already
    RCC->APB1ENR |= (1UL << 21); // Enable I2C1 clock

    GPIO_SetMode_I2C(GPIOB, PB6, FAST_SPEED);  // PB6 as I2C1 SCL, fast output speed
    GPIO_SetMode_I2C(GPIOB, PB7, FAST_SPEED);  // PB7 as I2C1 SDA, fast output speed

    // 3. I2C Peripheral Configuration Sequence
    I2C1->CR1 &= ~(1UL << 0); // Disable Peripheral during setup (PE = 0)

    // Set APB1 Clock Frequency: 45 MHz -> FREQ field = 45 (0x2D)
    I2C1->CR2 &= ~(0x3FUL);  // Clear the FREQ field (bits 5:0)
    I2C1->CR2 |= (45UL & 0x3FUL);  // FREQ = 45 (APB1 clock in MHz)

    // Set Clock Control Register (CCR) for Standard Mode (100 kHz)
    // CCR = 45 MHz / (2 * 100 kHz) = 225 = 0x0E1
    I2C1->CCR = 225UL;  // Clock control value for 100 kHz

    // Set TRISE Register: (1000ns * 45 MHz) + 1 = 46 = 0x2E
    I2C1->TRISE = 46UL;  // Maximum rise time setting

    // Enable Peripheral (PE = 1)
    I2C1->CR1 |= (1UL << 0);  // Turn the I2C peripheral on (PE = 1)
}
