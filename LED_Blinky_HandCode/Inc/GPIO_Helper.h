#include <stdbool.h>
#include <GPIO_Config.h> // To include boolean definitions

void GPIO_Write(GPIO_TypeDef* GPIOx,uint8_t pin, bool value);
void GPIO_Toggle(GPIO_TypeDef* GPIOx,uint8_t pin);
bool GPIO_Read(GPIO_TypeDef* GPIOx,uint8_t pin);