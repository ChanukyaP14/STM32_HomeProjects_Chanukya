#include<HW_Reg_Data.h>  // Register base addresses and integer types

typedef struct  // SysTick register layout
{
    volatile uint32_t CTRL;   // Offset 0x00: SysTick Control and Status Register
    volatile uint32_t LOAD;   // Offset 0x04: SysTick Reload Value Register
    volatile uint32_t VAL;    // Offset 0x08: SysTick Current Value Register
    volatile uint32_t CALIB;  // Offset 0x0C: SysTick Calibration Value Register
} SysTick_TypeDef;  // End of the SysTick register layout

#define SysTick         ((SysTick_TypeDef *) SYSTICK_BASE)  // SysTick registers at their base address

#define TICKS 180000  // 180000 ticks of a 180 MHz clock = 1 ms
extern volatile uint32_t msCounter;  // Millisecond counter defined in SysTick_Config.c
void OneMs_Interrupt_Init(uint32_t Ticks);  // Start the 1 ms interrupt
void Delay_msec(uint32_t ms);  // Busy-wait delay in ms
