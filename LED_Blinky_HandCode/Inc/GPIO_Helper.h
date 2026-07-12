#include <stdbool.h>
#include <GPIO_Config.h> // To include boolean definitions

void GPIO_Write(uint8_t pin, bool value);
void GPIO_Toggle(uint8_t pin);
bool GPIO_Read(uint8_t pin);