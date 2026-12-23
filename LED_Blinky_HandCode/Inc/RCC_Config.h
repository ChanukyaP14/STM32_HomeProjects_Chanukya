#include<HW_Reg_Data.h>  // Register base addresses and integer types

typedef struct  // RCC register layout
{
    volatile uint32_t CR;         // Offset 0x00: Clock Control Register
    volatile uint32_t PLLCFGR;    // Offset 0x04: PLL Configuration Register
    volatile uint32_t CFGR;       // Offset 0x08: Clock Configuration Register
    volatile uint32_t CIR;        // Offset 0x0C: Clock Interrupt Register
    volatile uint32_t AHB1RSTR;   // Offset 0x10: AHB1 Peripheral Reset Register
    volatile uint32_t AHB2RSTR;   // Offset 0x14: AHB2 Peripheral Reset Register
    volatile uint32_t AHB3RSTR;   // Offset 0x18: AHB3 Peripheral Reset Register
    uint32_t          RESERVED0;  // Offset 0x1C: Reserved memory space
    volatile uint32_t APB1RSTR;   // Offset 0x20: APB1 Peripheral Reset Register
    volatile uint32_t APB2RSTR;   // Offset 0x24: APB2 Peripheral Reset Register
    uint32_t          RESERVED1[2];// Offset 0x28 - 0x2C: Reserved memory space
    volatile uint32_t AHB1ENR;    // Offset 0x30: AHB1 Peripheral Clock Enable Register
    volatile uint32_t AHB2ENR;    // Offset 0x34: AHB2 Peripheral Clock Enable Register
    volatile uint32_t AHB3ENR;    // Offset 0x38: AHB3 Peripheral Clock Enable Register
    uint32_t          RESERVED2;  // Offset 0x3C: Reserved memory space
    volatile uint32_t APB1ENR;    // Offset 0x40: APB1 Peripheral Clock Enable Register
    volatile uint32_t APB2ENR;    // Offset 0x44: APB2 Peripheral Clock Enable Register
    // ... remaining registers (LPENR, BDCR, CSR, etc.) can be mapped if needed
} RCC_TypeDef;  // End of the RCC register layout

/* Point directly to the physical hardware registers */
#define RCC           ((RCC_TypeDef *) RCC_BASE)  // RCC registers at their base address

void SysClck_Cfg(uint16_t M, uint16_t N, uint8_t P);  // Clock setup function
void RCC_Init(void);  // Clock init function

typedef struct  // Flash register layout
{
    volatile uint32_t ACR;      // Offset 0x00: Flash Access Control Register
    volatile uint32_t KEYR;     // Offset 0x04: Flash Key Register
    volatile uint32_t OPTKEYR;  // Offset 0x08: Flash Option Key Register
    volatile uint32_t SR;       // Offset 0x0C: Flash Status Register
    volatile uint32_t CR;       // Offset 0x10: Flash Control Register
    volatile uint32_t OPTCR;    // Offset 0x14: Flash Option Control Register
    volatile uint32_t OPTCR1;   // Offset 0x18: Flash Option Control Register 1
} FLASH_TypeDef;  // End of the Flash register layout

#define FLASH         ((FLASH_TypeDef *) FLASH_R_BASE)  // Flash registers at their base address