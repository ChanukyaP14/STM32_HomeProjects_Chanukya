#include <stdbool.h>  // Boolean type
#include <GPIO_Config.h> // To include boolean definitions

#define MOTOR1 0  // Motor index 0
#define MOTOR2 1  // Motor index 1

/* L298N direction pins */
#define M1_IN1  PC7  // Motor 1 IN1 pin on PC7
#define M1_IN2  PC8  // Motor 1 IN2 pin on PC8
#define M2_IN3  PC9  // Motor 2 IN3 pin on PC9
#define M2_IN4  PC5  // Motor 2 IN4 pin on PC5

typedef enum { MOTOR_STOP = 0, MOTOR_FWD, MOTOR_REV } Motor_Dir;  // Direction choices for a motor
void Motor_SetDir(uint8_t Motor, Motor_Dir dir);  // Set motor direction pins
void Motor_SetDuty(uint8_t Motor, uint8_t percent);  // Set motor PWM duty in percent
void Motor_SetCommand(uint8_t Motor, float cmd);  // Set motor from a 0.0 to 1.0 command
void GPIO_Write(GPIO_TypeDef* GPIOx,uint8_t pin, bool value);  // Write a pin high or low
void GPIO_Toggle(GPIO_TypeDef* GPIOx,uint8_t pin);  // Flip a pin
bool GPIO_Read(GPIO_TypeDef* GPIOx,uint8_t pin);  // Read a pin
bool Get_Motor_Direction (uint8_t Motor);  // Encoder DIR bit of a motor
int32_t Get_MotorSpeed_RPM(uint8_t Motor, uint16_t sample_time_sec, uint16_t encoder_ppr);  // Integer RPM from encoder ticks
float Get_MotorSpeed_RPM_F(uint8_t Motor, float sample_time_ms, uint16_t encoder_ppr);  // Float RPM from encoder ticks
