#include <stdint.h>
#include <stdbool.h>

/* --- HARDWARE MAPPING CONFIGURATION --- */
#define PERIPH_BASE     0x40000000UL
#define AHB1PERIPH_BASE (PERIPH_BASE + 0x00020000UL)
#define APB1PERIPH_BASE         (PERIPH_BASE)
#define APB2PERIPH_BASE         (PERIPH_BASE + 0x00010000UL)

/* APB1 Peripherals */
#define USART2_BASE             (APB1PERIPH_BASE + 0x4400UL)
#define USART3_BASE             (APB1PERIPH_BASE + 0x4800UL)
#define UART4_BASE              (APB1PERIPH_BASE + 0x4C00UL)
#define UART5_BASE              (APB1PERIPH_BASE + 0x5000UL)

/* APB2 Peripherals */
#define USART1_BASE             (APB2PERIPH_BASE + 0x1000UL)
#define USART6_BASE             (APB2PERIPH_BASE + 0x1400UL)


/* GPIO Port Base Addresses for STM32F446RE */
#define GPIOA_BASE      (AHB1PERIPH_BASE + 0x0000UL)
#define GPIOB_BASE      (AHB1PERIPH_BASE + 0x0400UL)
#define GPIOC_BASE      (AHB1PERIPH_BASE + 0x0800UL)
#define GPIOD_BASE      (AHB1PERIPH_BASE + 0x0C00UL)
#define GPIOE_BASE      (AHB1PERIPH_BASE + 0x1000UL)
#define GPIOF_BASE      (AHB1PERIPH_BASE + 0x1400UL)
#define GPIOG_BASE      (AHB1PERIPH_BASE + 0x1800UL)
#define GPIOH_BASE      (AHB1PERIPH_BASE + 0x1C00UL)

#define RCC_AHB1ENR   ((volatile uint32_t *)0x40023830UL) // Clock enable register address
/* Physical Base Address of RCC on STM32F446 */
#define RCC_BASE      0x40023800UL 
/* Physical Base Address of Flash Memory Interface */
#define FLASH_R_BASE  0x40023C00UL 
/* Physical Base Address of the Cortex-M4 SysTick Peripheral */
#define SYSTICK_BASE    0xE000E010UL 
