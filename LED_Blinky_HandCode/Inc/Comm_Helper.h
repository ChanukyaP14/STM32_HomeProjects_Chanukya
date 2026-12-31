#ifndef COMM_HELPER_H
#define COMM_HELPER_H
#include<Comm_Config.h>

typedef struct {
    int16_t x;
    int16_t y;
    int16_t z;
} MPU6050_Accel_t;

void USARTx_Write_Char(USART_REG* USARTx, uint8_t Data);
void USARTx_Write_Str(USART_REG* USARTx, const char *str);
uint8_t USARTx_Read_Char(USART_REG* USARTx);
uint8_t MPU6050_Read_Reg(uint8_t dev_addr, uint8_t reg_addr);
void MPU6050_Write_Reg(uint8_t dev_addr, uint8_t reg_addr, uint8_t data);
uint8_t I2C1_Read_Nack(void);
uint8_t I2C1_Read_Ack(void);
void I2C1_Write_Data(uint8_t data);
void I2C1_Write_Address(uint8_t address, bool is_read);
void I2C1_Stop(void);
void I2C1_Start(void);
void MPU6050_Read_Accel(MPU6050_Accel_t *accel);
void MPU6050_DLPF_Enbl(uint16_t Bw);



#endif
