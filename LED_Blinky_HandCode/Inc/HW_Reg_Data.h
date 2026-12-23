#include <stdint.h>  // Fixed-width integer types
#include <stdbool.h>  // bool type
#include <stdio.h>  // snprintf and printf


/* --- HARDWARE MAPPING CONFIGURATION --- */
#define PERIPH_BASE     0x40000000UL  // Start of the peripheral address space
#define AHB1PERIPH_BASE (PERIPH_BASE + 0x00020000UL)  // AHB1 bus base (GPIO ports)
#define APB1PERIPH_BASE         (PERIPH_BASE)  // APB1 bus base
#define APB2PERIPH_BASE         (PERIPH_BASE + 0x00010000UL)  // APB2 bus base

/* APB1 Peripherals */
#define USART2_BASE             (APB1PERIPH_BASE + 0x4400UL)  // USART2 base address
#define USART3_BASE             (APB1PERIPH_BASE + 0x4800UL)  // USART3 base address
#define UART4_BASE              (APB1PERIPH_BASE + 0x4C00UL)  // UART4 base address
#define UART5_BASE              (APB1PERIPH_BASE + 0x5000UL)  // UART5 base address

/* APB2 Peripherals */
#define USART1_BASE             (APB2PERIPH_BASE + 0x1000UL)  // USART1 base address
#define USART6_BASE             (APB2PERIPH_BASE + 0x1400UL)  // USART6 base address

#define I2C1_BASE     (0x40005400UL)  // I2C1 base address
#define I2C1          ((I2C_REG *) I2C1_BASE)  // I2C1 registers

#define TIM2_BASE     (APB1PERIPH_BASE + 0x0000UL) /* 0x40000000 */
#define TIM2          ((TIM_TypeDef  *) TIM2_BASE)  // TIM2 registers

#define TIM3_BASE     (APB1PERIPH_BASE + 0x0400UL) /* 0x40000400 */
#define TIM3          ((TIM_TypeDef  *) TIM3_BASE)  // TIM3 registers

#define TIM1_BASE     (APB2PERIPH_BASE + 0x0000UL) /* 0x40010000 */
#define TIM1          ((TIM1_TypeDef  *) TIM1_BASE)  // TIM1 registers
/* GPIO Port Base Addresses for STM32F446RE */
#define GPIOA_BASE      (AHB1PERIPH_BASE + 0x0000UL)  // GPIOA base address
#define GPIOB_BASE      (AHB1PERIPH_BASE + 0x0400UL)  // GPIOB base address
#define GPIOC_BASE      (AHB1PERIPH_BASE + 0x0800UL)  // GPIOC base address
#define GPIOD_BASE      (AHB1PERIPH_BASE + 0x0C00UL)  // GPIOD base address
#define GPIOE_BASE      (AHB1PERIPH_BASE + 0x1000UL)  // GPIOE base address
#define GPIOF_BASE      (AHB1PERIPH_BASE + 0x1400UL)  // GPIOF base address
#define GPIOG_BASE      (AHB1PERIPH_BASE + 0x1800UL)  // GPIOG base address
#define GPIOH_BASE      (AHB1PERIPH_BASE + 0x1C00UL)  // GPIOH base address

#define RCC_AHB1ENR   ((volatile uint32_t *)0x40023830UL) // Clock enable register address
/* Physical Base Address of RCC on STM32F446 */
#define RCC_BASE      0x40023800UL   // RCC base address
/* Physical Base Address of Flash Memory Interface */
#define FLASH_R_BASE  0x40023C00UL   // Flash interface base address
/* Physical Base Address of the Cortex-M4 SysTick Peripheral */
#define SYSTICK_BASE    0xE000E010UL   // SysTick base address


#define MPU6050_ADDR       0x68 // Default I2C address (AD0 pin connected to GND)
#define MPU6050_WHO_AM_I   0x75 // Should return 0x68
#define MPU6050_PWR_MGMT_1 0x6B // Power Management 1 Register
#define MPU6050_ACCEL_XOUT_H  0x3B  // First accel data register (X high byte)


/* ---- Cortex-M4 System Control Block ---- */
#define SCB_CPACR_ADDR        0xE000ED88UL  // Address of the coprocessor access control register
#define SCB_CPACR             (*(volatile uint32_t *)SCB_CPACR_ADDR)  // CPACR as a register you can read and write

#define CPACR_CP10_CP11_POS   20U  // CP10/CP11 field starts at bit 20
#define CPACR_CP10_CP11_FULL  (0xFUL << CPACR_CP10_CP11_POS)   /* CP10 and CP11 full access */
