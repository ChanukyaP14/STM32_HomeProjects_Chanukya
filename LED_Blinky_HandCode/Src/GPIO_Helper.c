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
         return (uint8_t)((TIM2->CR1 >> 4) & 0x01UL);
    }
}

float Get_MotorSpeed_RPM(uint8_t Motor, float sample_time_sec, uint16_t encoder_ppr)
{
    static int32_t prev_count = 0;
    
    /* Read current hardware count */
    int32_t current_count =  !Motor ? (int32_t)TIM2->CNT : (int32_t)TIM2->CNT;
    
    /* Calculate tick change since last invocation */
    int32_t delta_ticks = current_count - prev_count;
    prev_count = current_count;

    /* Handle sign if motor moved backwards during sample window */
    if (delta_ticks < 0) {
        delta_ticks = -delta_ticks;
    }

    /* Convert tick difference to revolutions */
    float total_ppr = (float)(encoder_ppr * 4U); /* 4x decoding resolution */
    float revolutions = (float)delta_ticks / total_ppr;

    /* Convert revolutions per sample time to RPM */
    float rpm = (revolutions / sample_time_sec) * 60.0f;

    return rpm;
}