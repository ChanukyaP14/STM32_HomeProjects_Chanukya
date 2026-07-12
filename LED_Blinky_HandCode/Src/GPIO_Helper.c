#include <GPIO_Helper.h>

void GPIO_Write(uint8_t pin, bool value) // Currently only GPIOB. Can scale it higher in GPIO_Config.h
{
    if(!value)
    {
        GPIOB->BSRR = 1UL << (16U + pin);
    }
    else
    {
        GPIOB->BSRR = 1UL << pin;
    }
}
void GPIO_Toggle(uint8_t pin) // Currently only GPIOB. Can scale it higher in GPIO_Config.h
{
        GPIOB->ODR ^= (1UL << pin);
}
bool GPIO_Read(uint8_t pin) // Currently only GPIOB. Can scale it higher in GPIO_Config.h
{
    return (bool)((GPIOB->IDR & (1UL << pin)) >> pin);
}