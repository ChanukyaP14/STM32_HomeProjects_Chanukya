#ifndef GPIO_CONFIG_H
#define GPIO_CONFIG_H

#include<HW_Reg_Data.h>

//#############################################################################################################
/* GPIO section*/
/* Macros for individual GPIOB pins*/
#define PB0 0
#define PB1 1
#define PB2 2
#define PB3 3
#define PB4 4
#define PB5 5
#define PB6 6
#define PB7 7
#define PB8 8
#define PB9 9
#define PB10 10
#define PB11 11
#define PB12 12
#define PB13 13
#define PB14 14
#define PB15 15

/* Macros for individual GPIOA pins*/
#define PA0 0
#define PA1 1
#define PA2 2
#define PA3 3
#define PA4 4
#define PA5 5
#define PA6 6
#define PA7 7
#define PA8 8
#define PA9 9
#define PA10 10
#define PA11 11
#define PA12 12
#define PA13 13
#define PA14 14
#define PA15 15

/* Macros for individual GPIOC pins*/
#define PC0 0
#define PC1 1
#define PC2 2
#define PC3 3
#define PC4 4
#define PC5 5
#define PC6 6
#define PC7 7
#define PC8 8
#define PC9 9
#define PC10 10
#define PC11 11
#define PC12 12
#define PC13 13
#define PC14 14
#define PC15 15

/* Macros for GPIO modes*/
// #define INPUT_MODE 0
// #define OUTPUT_MODE 1
// #define AF_MODE 2
// #define ANALOG_MODE 3
/*Converted to enum*/
typedef enum 
{
    INPUT_MODE = 0,
    OUTPUT_MODE,
    AF_MODE,
    ANALOG_MODE
}GPIO_InputMode;

/* Macros for GPIO pupdr*/
// #define NPUPD 0
// #define PULL_UP 1
// #define PULL_DOWN 2
/*Converted to enum*/
typedef enum 
{
    NPUPD = 0,
    PULL_UP,
    PULL_DOWN
}GPIO_PullMode;

/*Macros for GPIO Speed*/
// #define LOW_SPEED 0
// #define MEDIUM_SPEED 1
// #define FAST_SPEED 2
// #define HIGH_SPEED 3
/*Converted to enum*/
typedef enum
{
    LOW_SPEED = 0,
    MEDIUM_SPEED,
    FAST_SPEED,
    HIGH_SPEED
}GPIO_Speed;

/*Macros for GPIO otyper (31-16 bits reserved, 15-0 bits for Configuring 16 GPIO pins)*/
// #define O_PUSH_PULL 0
// #define O_OPEN_DRAIN 1
/*Converted to enum*/
typedef enum
{
    O_PUSH_PULL = 0,
    O_OPEN_DRAIN
}GPIO_OutputType;

//Points directly to the physical hardware registers
#define GPIOA   ((GPIO_TypeDef *) GPIOA_BASE)
#define GPIOB   ((GPIO_TypeDef *) GPIOB_BASE)
#define GPIOC   ((GPIO_TypeDef *) GPIOC_BASE)
#define GPIOD   ((GPIO_TypeDef *) GPIOD_BASE)
#define GPIOE   ((GPIO_TypeDef *) GPIOE_BASE)
#define GPIOF   ((GPIO_TypeDef *) GPIOF_BASE)
#define GPIOG   ((GPIO_TypeDef *) GPIOG_BASE)
#define GPIOH   ((GPIO_TypeDef *) GPIOH_BASE)
//GPIO Enum including address offsets for its includes
typedef struct
{
    volatile uint32_t MODER;    // Offset 0x00
    volatile uint32_t OTYPER;   // Offset 0x04
    volatile uint32_t OSPEEDER; // Offset 0x08
    volatile uint32_t PUPDR;    // Offset 0x0C
    volatile uint32_t IDR;      // Offset 0x10
    volatile uint32_t ODR;      // Offset 0x14
    volatile uint32_t BSRR;     // Offset 0x18
    volatile uint32_t LCKR;     // Offset 0x1C
    volatile uint32_t AFR[2];   /* GPIO alternate function registers,   Address offset: 0x20-0x24 */
} GPIO_TypeDef;

typedef struct
{
  volatile uint32_t CR1;      /* Offset: 0x00 - Control register 1 */
  volatile uint32_t CR2;      /* Offset: 0x04 - Control register 2 */
  volatile uint32_t SMCR;     /* Offset: 0x08 - Slave mode control register */
  volatile uint32_t DIER;     /* Offset: 0x0C - DMA/Interrupt enable register */
  volatile uint32_t SR;       /* Offset: 0x10 - Status register */
  volatile uint32_t EGR;      /* Offset: 0x14 - Event generation register */
  volatile uint32_t CCMR1;    /* Offset: 0x18 - Capture/compare mode register 1 */
  volatile uint32_t CCMR2;    /* Offset: 0x1C - Capture/compare mode register 2 */
  volatile uint32_t CCER;     /* Offset: 0x20 - Capture/compare enable register */
  volatile uint32_t CNT;      /* Offset: 0x24 - Counter register */
  volatile uint32_t PSC;      /* Offset: 0x28 - Prescaler */
  volatile uint32_t ARR;      /* Offset: 0x2C - Auto-reload register */
  uint32_t          RESERVED0; /* 0x30 */
  volatile uint32_t CCR1;      /* 0x34 */
  volatile uint32_t CCR2;      /* 0x38 */
  volatile uint32_t CCR3;      /* 0x3C */
  volatile uint32_t CCR4;      /* 0x40 */
  uint32_t          RESERVED1; /* 0x44 */
  volatile uint32_t DCR;       /* 0x48 */
  volatile uint32_t DMAR;      /* 0x4C */
  volatile uint32_t OR;        /* 0x50, TIM2 only */
} TIM_TypeDef;

typedef struct
{
  volatile uint32_t CR1;      /* Offset: 0x00 - Control register 1 */
  volatile uint32_t CR2;      /* Offset: 0x04 - Control register 2 */
  volatile uint32_t SMCR;     /* Offset: 0x08 - Slave mode control register */
  volatile uint32_t DIER;     /* Offset: 0x0C - DMA/Interrupt enable register */
  volatile uint32_t SR;       /* Offset: 0x10 - Status register */
  volatile uint32_t EGR;      /* Offset: 0x14 - Event generation register */
  volatile uint32_t CCMR1;    /* Offset: 0x18 - Capture/compare mode register 1 */
  volatile uint32_t CCMR2;    /* Offset: 0x1C - Capture/compare mode register 2 */
  volatile uint32_t CCER;     /* Offset: 0x20 - Capture/compare enable register */
  volatile uint32_t CNT;      /* Offset: 0x24 - Counter register */
  volatile uint32_t PSC;      /* Offset: 0x28 - Prescaler */
  volatile uint32_t ARR;      /* Offset: 0x2C - Auto-reload register */
  volatile uint32_t RCR;
  volatile uint32_t CCR1;
  volatile uint32_t CCR2;
  volatile uint32_t CCR3;
  volatile uint32_t CCR4;
  volatile uint32_t BDTR;
  volatile uint32_t DCR;
  volatile uint32_t DMAR;
} TIM1_TypeDef;
// /* Dummy variables for GPIO registers*/
// uint32_t GPIOB_MODER = 0x00;
// uint32_t GPIOB_OTYPER = 0x00;
// uint32_t GPIOB_OSPEEDER = 0x00;
// uint32_t GPIOB_PUPDR = 0x00;
// uint32_t GPIOB_BSRR = 0x00;
// uint32_t GPIOB_LCKR = 0x00;
// uint32_t GPIOB_IDR = 0x00;
// uint32_t GPIOB_ODR = 0x00;

/* Function definition for setting default config*/
//#############################################################################################################
/* RCC section*/

// uint32_t RCC_AHB1ENR = 0x00; //Dummy for RCC_AHB1ENR register

/* Enum for RCC arbitration*/
typedef enum
{
    RCC_GPIOA = 0,
    RCC_GPIOB,
    RCC_GPIOC,
    RCC_GPIOD,
    RCC_GPIOE,
    RCC_GPIOF,
    RCC_GPIOG,
    RCC_GPIOH
}RCC_GPIO_Which;

void Enable_GPIO_Clock(RCC_GPIO_Which GPIO_Which);
void GPIO_Init(void);
void GPIO_OutputSet(GPIO_TypeDef* GPIOx, uint8_t Pin,  GPIO_Speed Speed, GPIO_OutputType Type);
void GPIO_DefaultSet(GPIO_TypeDef* GPIOx, uint8_t Pin);
void GPIO_InputSet(GPIO_TypeDef* GPIOx, uint8_t Pin, GPIO_Speed Speed, GPIO_PullMode Pull);
void GPIO_SetMode_I2C(GPIO_TypeDef* GPIOx, uint8_t Pin, GPIO_Speed Speed);

void Enable_TIM1();
void Enable_TIM2();
void Enable_TIM3();
void TIM1_Config(void);
void TIM2_Config(void);
void TIM3_Config(void);

#endif
