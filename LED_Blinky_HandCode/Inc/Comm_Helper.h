#ifndef COMM_HELPER_H  // Header guard start
#define COMM_HELPER_H  // Header guard define
#include<Comm_Config.h>  // USART and I2C types

typedef struct {  // Raw accel reading from the MPU6050
    int16_t x;  // Raw X accel counts
    int16_t y;  // Raw Y accel counts
    int16_t z;  // Raw Z accel counts
} MPU6050_Accel_t;  // End of accel struct

void USARTx_Write_Char(USART_REG* USARTx, uint8_t Data);  // Send one byte
void USARTx_Write_Str(USART_REG* USARTx, const char *str);  // Send a string
uint8_t USARTx_Read_Char(USART_REG* USARTx);  // Receive one byte
uint8_t MPU6050_Read_Reg(uint8_t dev_addr, uint8_t reg_addr);  // Read an MPU6050 register
void MPU6050_Write_Reg(uint8_t dev_addr, uint8_t reg_addr, uint8_t data);  // Write an MPU6050 register
uint8_t I2C1_Read_Nack(void);  // I2C read, NACK the byte
uint8_t I2C1_Read_Ack(void);  // I2C read, ACK the byte
void I2C1_Write_Data(uint8_t data);  // I2C write one byte
void I2C1_Write_Address(uint8_t address, bool is_read);  // I2C send address and read/write bit
void I2C1_Stop(void);  // I2C stop
void I2C1_Start(void);  // I2C start
void MPU6050_Read_Accel(MPU6050_Accel_t *accel);  // Read accel X, Y, Z




#endif  // Header guard end
