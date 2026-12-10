#include<HW_Reg_Data.h>

typedef struct
{
    volatile uint32_t CTRL;   // Offset 0x00: SysTick Control and Status Register
    volatile uint32_t LOAD;   // Offset 0x04: SysTick Reload Value Register
    volatile uint32_t VAL;    // Offset 0x08: SysTick Current Value Register
    volatile uint32_t CALIB;  // Offset 0x0C: SysTick Calibration Value Register
} SysTick_TypeDef;

#define SysTick         ((SysTick_TypeDef *) SYSTICK_BASE)

#define TICKS 180000
extern volatile uint32_t msCounter;
void OneMs_Interrupt_Init(uint32_t Ticks);
void Delay_msec(uint32_t ms);
