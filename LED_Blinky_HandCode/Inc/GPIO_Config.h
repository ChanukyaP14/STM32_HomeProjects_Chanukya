#ifndef GPIO_CONFIG_H  // Header guard start
#define GPIO_CONFIG_H  // Header guard define

#include<HW_Reg_Data.h>  // Base addresses and integer types

//#############################################################################################################
/* GPIO section*/
/* Macros for individual GPIOB pins*/
#define PB0 0  // GPIOB pin 0
#define PB1 1  // GPIOB pin 1
#define PB2 2  // GPIOB pin 2
#define PB3 3  // GPIOB pin 3
#define PB4 4  // GPIOB pin 4
#define PB5 5  // GPIOB pin 5
#define PB6 6  // GPIOB pin 6
#define PB7 7  // GPIOB pin 7
#define PB8 8  // GPIOB pin 8
#define PB9 9  // GPIOB pin 9
#define PB10 10  // GPIOB pin 10
#define PB11 11  // GPIOB pin 11
#define PB12 12  // GPIOB pin 12
#define PB13 13  // GPIOB pin 13
#define PB14 14  // GPIOB pin 14
#define PB15 15  // GPIOB pin 15

/* Macros for individual GPIOA pins*/
#define PA0 0  // GPIOA pin 0
#define PA1 1  // GPIOA pin 1
#define PA2 2  // GPIOA pin 2
#define PA3 3  // GPIOA pin 3
#define PA4 4  // GPIOA pin 4
#define PA5 5  // GPIOA pin 5
#define PA6 6  // GPIOA pin 6
#define PA7 7  // GPIOA pin 7
#define PA8 8  // GPIOA pin 8
#define PA9 9  // GPIOA pin 9
#define PA10 10  // GPIOA pin 10
#define PA11 11  // GPIOA pin 11
#define PA12 12  // GPIOA pin 12
#define PA13 13  // GPIOA pin 13
#define PA14 14  // GPIOA pin 14
#define PA15 15  // GPIOA pin 15

/* Macros for individual GPIOC pins*/
#define PC0 0  // GPIOC pin 0
#define PC1 1  // GPIOC pin 1
#define PC2 2  // GPIOC pin 2
#define PC3 3  // GPIOC pin 3
#define PC4 4  // GPIOC pin 4
#define PC5 5  // GPIOC pin 5
#define PC6 6  // GPIOC pin 6
#define PC7 7  // GPIOC pin 7
#define PC8 8  // GPIOC pin 8
#define PC9 9  // GPIOC pin 9
#define PC10 10  // GPIOC pin 10
#define PC11 11  // GPIOC pin 11
#define PC12 12  // GPIOC pin 12
#define PC13 13  // GPIOC pin 13
#define PC14 14  // GPIOC pin 14
#define PC15 15  // GPIOC pin 15

/* Macros for GPIO modes*/
// #define INPUT_MODE 0
// #define OUTPUT_MODE 1
// #define AF_MODE 2
// #define ANALOG_MODE 3
/*Converted to enum*/
typedef enum   // Pin mode choices
{
    INPUT_MODE = 0,  // Input mode (0)
    OUTPUT_MODE,  // Output mode (1)
    AF_MODE,  // Alternate-function mode (2)
    ANALOG_MODE  // Analog mode (3)
}GPIO_InputMode;  // End of mode choices

/* Macros for GPIO pupdr*/
// #define NPUPD 0
// #define PULL_UP 1
// #define PULL_DOWN 2
/*Converted to enum*/
typedef enum   // Pull-up/pull-down choices
{
    NPUPD = 0,  // No pull (0)
    PULL_UP,  // Pull-up (1)
    PULL_DOWN  // Pull-down (2)
}GPIO_PullMode;  // End of pull choices

/*Macros for GPIO Speed*/
// #define LOW_SPEED 0
// #define MEDIUM_SPEED 1
// #define FAST_SPEED 2
// #define HIGH_SPEED 3
/*Converted to enum*/
typedef enum  // Output speed choices
{
    LOW_SPEED = 0,  // Low speed (0)
    MEDIUM_SPEED,  // Medium speed (1)
    FAST_SPEED,  // Fast speed (2)
    HIGH_SPEED  // High speed (3)
}GPIO_Speed;  // End of speed choices

/*Macros for GPIO otyper (31-16 bits reserved, 15-0 bits for Configuring 16 GPIO pins)*/
// #define O_PUSH_PULL 0
// #define O_OPEN_DRAIN 1
/*Converted to enum*/
typedef enum  // Output type choices
{
    O_PUSH_PULL = 0,  // Push-pull (0)
    O_OPEN_DRAIN  // Open-drain (1)
}GPIO_OutputType;  // End of output type choices

//Points directly to the physical hardware registers
#define GPIOA   ((GPIO_TypeDef *) GPIOA_BASE)  // GPIOA registers
#define GPIOB   ((GPIO_TypeDef *) GPIOB_BASE)  // GPIOB registers
#define GPIOC   ((GPIO_TypeDef *) GPIOC_BASE)  // GPIOC registers
#define GPIOD   ((GPIO_TypeDef *) GPIOD_BASE)  // GPIOD registers
#define GPIOE   ((GPIO_TypeDef *) GPIOE_BASE)  // GPIOE registers
#define GPIOF   ((GPIO_TypeDef *) GPIOF_BASE)  // GPIOF registers
#define GPIOG   ((GPIO_TypeDef *) GPIOG_BASE)  // GPIOG registers
#define GPIOH   ((GPIO_TypeDef *) GPIOH_BASE)  // GPIOH registers
//GPIO Enum including address offsets for its includes
typedef struct  // GPIO port register layout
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
} GPIO_TypeDef;  // End of GPIO register layout

typedef struct  // Register layout for TIM2 and TIM3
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
} TIM_TypeDef;  // End of TIM2/TIM3 layout

typedef struct  // Register layout for TIM1 (advanced timer)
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
  volatile uint32_t RCR;  // Repetition counter
  volatile uint32_t CCR1;  // Capture/compare 1 (PWM duty for PA8)
  volatile uint32_t CCR2;  // Capture/compare 2 (PWM duty for PA9)
  volatile uint32_t CCR3;  // Capture/compare 3
  volatile uint32_t CCR4;  // Capture/compare 4
  volatile uint32_t BDTR;  // Break and dead-time register (holds MOE)
  volatile uint32_t DCR;  // DMA control register
  volatile uint32_t DMAR;  // DMA address for full transfer
} TIM1_TypeDef;  // End of TIM1 layout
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
typedef enum  // Port letters for the clock-enable function
{
    RCC_GPIOA = 0,  // Port A (0)
    RCC_GPIOB,  // Port B (1)
    RCC_GPIOC,  // Port C (2)
    RCC_GPIOD,  // Port D (3)
    RCC_GPIOE,  // Port E (4)
    RCC_GPIOF,  // Port F (5)
    RCC_GPIOG,  // Port G (6)
    RCC_GPIOH  // Port H (7)
}RCC_GPIO_Which;  // End of port letters

void Enable_GPIO_Clock(RCC_GPIO_Which GPIO_Which);  // Turn on a GPIO port clock
void GPIO_Init(void);  // Set up every pin and timer
void GPIO_OutputSet(GPIO_TypeDef* GPIOx, uint8_t Pin,  GPIO_Speed Speed, GPIO_OutputType Type);  // Configure an output pin
void GPIO_DefaultSet(GPIO_TypeDef* GPIOx, uint8_t Pin);  // Put a pin in the low-power default
void GPIO_InputSet(GPIO_TypeDef* GPIOx, uint8_t Pin, GPIO_Speed Speed, GPIO_PullMode Pull);  // Configure an input pin
void GPIO_SetMode_I2C(GPIO_TypeDef* GPIOx, uint8_t Pin, GPIO_Speed Speed);  // Configure a pin for I2C

void Enable_TIM1();  // Turn on TIM1 clock
void Enable_TIM2();  // Turn on TIM2 clock
void Enable_TIM3();  // Turn on TIM3 clock
void TIM1_Config(void);  // Configure TIM1 PWM
void TIM2_Config(void);  // Configure TIM2 encoder
void TIM3_Config(void);  // Configure TIM3 encoder

#endif  // Header guard end
