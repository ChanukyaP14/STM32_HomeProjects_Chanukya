#ifndef COMM_CONFIG_H  // Header guard start
#define COMM_CONFIG_H  // Header guard define

#include<HW_Reg_Data.h>  // Base addresses and integer types

typedef struct  // USART register layout
{
    volatile uint32_t SR;     /*!< USART Status register,                    Address offset: 0x00 */
    volatile uint32_t DR;     /*!< USART Data register,                      Address offset: 0x04 */
    volatile uint32_t BRR;    /*!< USART Baud rate register,                 Address offset: 0x08 */
    volatile uint32_t CR1;    /*!< USART Control register 1,                 Address offset: 0x0C */
    volatile uint32_t CR2;    /*!< USART Control register 2,                 Address offset: 0x10 */
    volatile uint32_t CR3;    /*!< USART Control register 3,                 Address offset: 0x14 */
    volatile uint32_t GTPR;   /*!< USART Guard time and prescaler register,  Address offset: 0x18 */
} USART_REG;  // End of USART register layout

// Register structure definition for I2C Peripheral
typedef struct  // I2C register layout
{
    volatile uint32_t CR1;   // Control Register 1
    volatile uint32_t CR2;   // Control Register 2
    volatile uint32_t OAR1;  // Own Address Register 1
    volatile uint32_t OAR2;  // Own Address Register 2
    volatile uint32_t DR;    // Data Register
    volatile uint32_t SR1;   // Status Register 1
    volatile uint32_t SR2;   // Status Register 2
    volatile uint32_t CCR;   // Clock Control Register
    volatile uint32_t TRISE; // TRISE Register
    volatile uint32_t FLTR;  // FLTR Register
} I2C_REG;  // End of I2C register layout


/* Peripheral instance mappings */
#define USART1                  ((USART_REG*)USART1_BASE)  // USART1 registers
#define USART2                  ((USART_REG*)USART2_BASE)  // USART2 registers
#define USART3                  ((USART_REG*)USART3_BASE)  // USART3 registers
#define UART4                   ((USART_REG*)UART4_BASE)  // UART4 registers
#define UART5                   ((USART_REG*)UART5_BASE)  // UART5 registers
#define USART6                  ((USART_REG*)USART6_BASE)  // USART6 registers


void Comm_Init(void);  // Set up the serial link
void Enable_USART2(bool BaudRate, bool Parity, uint8_t StopBits);  // Turn on and configure USART2
void Enable_I2C1(void);  // Turn on and configure I2C1


#endif  // Header guard end