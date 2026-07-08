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

/* Macros for GPIO modes*/
// #define INPUT_MODE 0
// #define OUTPUT_MODE 1
// #define AF_MODE 2
// #define ANALOG_MODE 3
/*Converted to enum*/
enum GPIO_InputMode
{
    INPUT_MODE = 0,
    OUTPUT_MODE,
    AF_MODE,
    ANALOG_MODE
};

/* Macros for GPIO pupdr*/
// #define NPUPD 0
// #define PULL_UP 1
// #define PULL_DOWN 2
/*Converted to enum*/
enum GPIO_PullMode
{
    NPUPD = 0,
    PULL_UP,
    PULL_DOWN
};

/*Macros for GPIO Speed*/
// #define LOW_SPEED 0
// #define MEDIUM_SPEED 1
// #define FAST_SPEED 2
// #define HIGH_SPEED 3
/*Converted to enum*/
enum GPIO_Speed
{
    LOW_SPEED = 0,
    MEDIUM_SPEED,
    FAST_SPEED,
    HIGH_SPEED
};

/*Macros for GPIO otyper (31-16 bits reserved, 15-0 bits for Configuring 16 GPIO pins)*/
// #define O_PUSH_PULL 0
// #define O_OPEN_DRAIN 1
/*Converted to enum*/
enum GPIO_OutputType
{
    O_PUSH_PULL = 0,
    O_OPEN_DRAIN
};

//Points directly to the physical hardware registers
#define GPIOB   ((GPIO_TypeDef *) GPIOB_BASE)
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
} GPIO_TypeDef;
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
void GPIO_DefaultSet(uint8_t Pin)
{
    GPIOB->MODER &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOB->MODER |= ANALOG_MODE << (2 * Pin);

    GPIOB->OSPEEDER &= ~(3UL << (2 * Pin)); 
    GPIOB->OSPEEDER |= (LOW_SPEED << (2 * Pin));

    GPIOB->PUPDR &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOB->PUPDR |= NPUPD << (2 * Pin);
}

void GPIO_InputSet(uint8_t Pin, GPIO_Speed Speed, GPIO_PullMode Pull)
{
    GPIOB->MODER &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOB->MODER |= INPUT_MODE << (2 * Pin);

    GPIOB->OSPEEDER &= ~(3UL << (2 * Pin)); 
    GPIOB->OSPEEDER |= (Speed << (2 * Pin));

    GPIOB->PUPDR &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOB->PUPDR |= Pull << (2 * Pin);
}

void GPIO_OutputSet(uint8_t Pin,  GPIO_Speed Speed, GPIO_OutputType Type)
{
    GPIOB->MODER &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOB->MODER |= OUTPUT_MODE << (2 * Pin);

    GPIOB->OSPEEDER &= ~(3UL << (2 * Pin)); 
    GPIOB->OSPEEDER |= (Speed << (2 * Pin));

    GPIOB->OTYPER &= ~(1UL << Pin); /*Clearing before setting*/
    GPIOB->OTYPER |= (Type << Pin);
}
//#############################################################################################################
/* RCC section*/

// uint32_t RCC_AHB1ENR = 0x00; //Dummy for RCC_AHB1ENR register

/* Enum for RCC arbitration*/
enum RCC_GPIO_Which
{
    RCC_GPIOA = 0,
    RCC_GPIOB,
    RCC_GPIOC,
    RCC_GPIOD,
    RCC_GPIOE,
    RCC_GPIOF,
    RCC_GPIOG,
    RCC_GPIOH
};

void Enable_GPIO_Clock(RCC_GPIO_Which GPIO_Which)
{
    *RCC_AHB1ENR |= (1UL << GPIO_Which); //No need for clearing as we are only enabling 
}