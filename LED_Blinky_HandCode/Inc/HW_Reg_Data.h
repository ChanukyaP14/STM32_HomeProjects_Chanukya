#include <stdint.h>
/* --- HARDWARE MAPPING CONFIGURATION --- */
#define GPIOB_BASE    0x40020400UL // Physical Base Address of GPIOB on STM32F446RE
#define RCC_AHB1ENR   ((volatile uint32_t *)0x40023830UL) // Clock enable register address
/* Physical Base Address of RCC on STM32F446 */
#define RCC_BASE      0x40023800UL 
/* Physical Base Address of Flash Memory Interface */
#define FLASH_R_BASE  0x40023C00UL 
/* Physical Base Address of the Cortex-M4 SysTick Peripheral */
#define SYSTICK_BASE    0xE000E010UL 
