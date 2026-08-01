#include <GPIO_Helper.h>

void GPIO_Write(GPIO_TypeDef* GPIOx, uint8_t pin, bool value) // Currently only GPIOB. Can scale it higher in GPIO_Config.h
{
    if(!value)
    {
        GPIOx->BSRR = 1UL << (16U + pin);
    }
    else
    {
        GPIOx->BSRR = 1UL << pin;
    }
}
void GPIO_Toggle(GPIO_TypeDef* GPIOx, uint8_t pin) // Currently only GPIOB. Can scale it higher in GPIO_Config.h
{
        GPIOx->ODR ^= (1UL << pin);
}
bool GPIO_Read(GPIO_TypeDef* GPIOx, uint8_t pin) // Currently only GPIOB. Can scale it higher in GPIO_Config.h
{
    return (bool)((GPIOx->IDR & (1UL << pin)) >> pin);
}

bool Get_Motor_Direction (uint8_t Motor)
{
    if(!Motor)
    {
        return (uint8_t)((TIM2->CR1 >> 4) & 0x01UL);
    }
    else
    {
         return (uint8_t)((TIM2->CR1 >> 4) & 0x01UL); //Change to TIM3 when Motor2 is also used
    }
}

int32_t Get_MotorSpeed_RPM(uint8_t Motor, uint16_t sample_time_ms, uint16_t encoder_ppr)
{
    static int32_t prev_count = 0;
    
    /* 1. Read hardware counter */
    int32_t current_count = (int32_t)TIM2->CNT; 
    
    /* 2. Compute tick delta */
    int32_t delta_ticks = current_count - prev_count;
    prev_count = current_count;

    if (delta_ticks < 0) {
        delta_ticks = -delta_ticks;
    }

    /* 3. Pure Integer RPM Calculation:
     * RPM = (delta_ticks * 60 * 1000) / (PPR * 4 * sample_time_ms)
     */
    uint32_t total_pulses_per_rev = (uint32_t)encoder_ppr * 4U;
    int32_t rpm = (delta_ticks * 60000L) / (int32_t)(total_pulses_per_rev * sample_time_ms);

    return rpm;
}