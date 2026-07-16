#ifndef COMM_CONFIG_H
#define COMM_CONFIG_H

#include<HW_Reg_Data.h>

typedef struct
{
    volatile uint32_t SR;     /*!< USART Status register,                    Address offset: 0x00 */
    volatile uint32_t DR;     /*!< USART Data register,                      Address offset: 0x04 */
    volatile uint32_t BRR;    /*!< USART Baud rate register,                 Address offset: 0x08 */
    volatile uint32_t CR1;    /*!< USART Control register 1,                 Address offset: 0x0C */
    volatile uint32_t CR2;    /*!< USART Control register 2,                 Address offset: 0x10 */
    volatile uint32_t CR3;    /*!< USART Control register 3,                 Address offset: 0x14 */
    volatile uint32_t GTPR;   /*!< USART Guard time and prescaler register,  Address offset: 0x18 */
} USART_REG;

/* Peripheral instance mappings */
#define USART1                  ((USART_REG*)USART1_BASE)
#define USART2                  ((USART_REG*)USART2_BASE)
#define USART3                  ((USART_REG*)USART3_BASE)
#define UART4                   ((USART_REG*)UART4_BASE)
#define UART5                   ((USART_REG*)UART5_BASE)
#define USART6                  ((USART_REG*)USART6_BASE)


void Comm_Init(void);
void Enable_USART2(bool BaudRate, bool Parity, uint8_t StopBits);

#endif