#include <stdbool.h>
#include <GPIO_Config.h> // To include boolean definitions

#define MOTOR1 0
#define MOTOR2 1


void GPIO_Write(GPIO_TypeDef* GPIOx,uint8_t pin, bool value);
void GPIO_Toggle(GPIO_TypeDef* GPIOx,uint8_t pin);
bool GPIO_Read(GPIO_TypeDef* GPIOx,uint8_t pin);
bool Get_Motor_Direction (uint8_t Motor);
int32_t Get_MotorSpeed_RPM(uint8_t Motor, uint16_t sample_time_sec, uint16_t encoder_ppr);
float Get_MotorSpeed_RPM_F(uint8_t Motor, float sample_time_ms, uint16_t encoder_ppr);
