#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>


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

#define I2C1_BASE     (0x40005400UL)
#define I2C1          ((I2C_REG *) I2C1_BASE)

#define TIM2_BASE     (APB1PERIPH_BASE + 0x0000UL) /* 0x40000000 */
#define TIM2          ((TIM_TypeDef  *) TIM2_BASE)

#define TIM3_BASE     (APB1PERIPH_BASE + 0x0400UL) /* 0x40000400 */
#define TIM3          ((TIM_TypeDef  *) TIM3_BASE)

#define TIM1_BASE     (APB2PERIPH_BASE + 0x0000UL) /* 0x40010000 */
#define TIM1          ((TIM1_TypeDef  *) TIM1_BASE)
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


#define MPU6050_ADDR       0x68 // Default I2C address (AD0 pin connected to GND)
#define MPU6050_WHO_AM_I   0x75 // Should return 0x68
#define MPU6050_PWR_MGMT_1 0x6B // Power Management 1 Register
#define MPU6050_ACCEL_XOUT_H  0x3B
#define MPU6050_CONFIG 0x1A


/* ---- Cortex-M4 System Control Block ---- */
#define SCB_CPACR_ADDR        0xE000ED88UL
#define SCB_CPACR             (*(volatile uint32_t *)SCB_CPACR_ADDR)

#define CPACR_CP10_CP11_POS   20U
#define CPACR_CP10_CP11_FULL  (0xFUL << CPACR_CP10_CP11_POS)   /* CP10 and CP11 full access */
