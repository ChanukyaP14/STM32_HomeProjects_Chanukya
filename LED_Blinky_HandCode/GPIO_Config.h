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
enum GPIO_InputMode
{
    INPUT_MODE,
    OUTPUT_MODE,
    AF_MODE,
    ANALOG_MODE
};

/* Macros for GPIO pupdr*/
// #define NPUPD 0
// #define PULL_UP 1
// #define PULL_DOWN 2
enum GPIO_PullMode
{
    NPUPD,
    PULL_UP,
    PULL_DOWN
};

/*Macros for GPIO Speed*/
// #define LOW_SPEED 0
// #define MEDIUM_SPEED 1
// #define FAST_SPEED 2
// #define HIGH_SPEED 3
enum GPIO_Speed
{
    LOW_SPEED,
    MEDIUM_SPEED,
    FAST_SPEED,
    HIGH_SPEED
};

/*Macros for GPIO otyper (31-16 bits reserved, 15-0 bits for Configuring 16 GPIO pins)*/
// #define O_PUSH_PULL 0
// #define O_OPEN_DRAIN 1
enum GPIO_OutputType
{
    O_PUSH_PULL,
    O_OPEN_DRAIN
};

/* Dummy variables for GPIO registers*/
uint32_t GPIOB_MODER = 0x00;
uint32_t GPIOB_OTYPER = 0x00;
uint32_t GPIOB_OSPEEDER = 0x00;
uint32_t GPIOB_PUPDR = 0x00;
uint32_t GPIOB_BSRR = 0x00;
uint32_t GPIOB_LCKR = 0x00;
uint32_t GPIOB_IDR = 0x00;
uint32_t GPIOB_ODR = 0x00;

/* Function definition for setting default config*/
void GPIO_DefaultSet(uint8_t Pin)
{
    GPIOB_MODER &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOB_MODER |= ANALOG_MODE << (2 * Pin);

    GPIOB_OSPEEDER &= ~(3UL << (2 * Pin)); 
    GPIOB_OSPEEDER |= (LOW_SPEED << (2 * Pin));

    GPIOB_PUPDR &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOB_PUPDR |= NPUPD << (2 * Pin);
}

void GPIO_InputSet(uint8_t Pin, GPIO_Speed Speed, GPIO_PullMode Pull)
{
    GPIOB_MODER &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOB_MODER |= INPUT_MODE << (2 * Pin);

    GPIOB_OSPEEDER &= ~(3UL << (2 * Pin)); 
    GPIOB_OSPEEDER |= (Speed << (2 * Pin));

    GPIOB_PUPDR &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOB_PUPDR |= Pull << (2 * Pin);
}

void GPIO_OutputSet(uint8_t Pin,  GPIO_Speed Speed, GPIO_OutputType Type)
{
    GPIOB_MODER &= ~(3UL << (2 * Pin)); /*Clearing before setting*/
    GPIOB_MODER |= OUTPUT_MODE << (2 * Pin);

    GPIOB_OSPEEDER &= ~(3UL << (2 * Pin)); 
    GPIOB_OSPEEDER |= (Speed << (2 * Pin));

    GPIOB_OTYPER &= ~(1UL << Pin); /*Clearing before setting*/
    GPIOB_OTYPER |= (Type << Pin);
}