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