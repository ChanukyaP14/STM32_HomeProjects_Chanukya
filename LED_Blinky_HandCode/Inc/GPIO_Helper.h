#include <stdbool.h>
#include <GPIO_Config.h> // To include boolean definitions

#define MOTOR1 0
#define MOTOR2 1

/* L298N direction pins */
#define M1_IN1  PC7
#define M1_IN2  PC8
#define M2_IN3  PC9
#define M2_IN4  PC5

typedef enum { MOTOR_STOP = 0, MOTOR_FWD, MOTOR_REV } Motor_Dir;
void Motor_SetDir(uint8_t Motor, Motor_Dir dir);
void Motor_SetDuty(uint8_t Motor, uint8_t percent);
void Motor_SetCommand(uint8_t Motor, float cmd);
void GPIO_Write(GPIO_TypeDef* GPIOx,uint8_t pin, bool value);
void GPIO_Toggle(GPIO_TypeDef* GPIOx,uint8_t pin);
bool GPIO_Read(GPIO_TypeDef* GPIOx,uint8_t pin);
bool Get_Motor_Direction (uint8_t Motor);
int32_t Get_MotorSpeed_RPM(uint8_t Motor, uint16_t sample_time_sec, uint16_t encoder_ppr);
float Get_MotorSpeed_RPM_F(uint8_t Motor, float sample_time_ms, uint16_t encoder_ppr);
