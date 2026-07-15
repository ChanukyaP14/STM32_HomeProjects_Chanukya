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