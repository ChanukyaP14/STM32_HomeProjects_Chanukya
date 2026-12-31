#include<Comm_Helper.h>

void USARTx_Write_Char(USART_REG* USARTx, uint8_t Data)
{
    while(!(USARTx->SR & (1UL << 7)))
    {
        // Poll until write is available
    }
    USARTx->DR = Data;

}

void USARTx_Write_Str(USART_REG* USARTx, const char *str)
{
    while (*str)
    {
        USARTx_Write_Char(USARTx, (uint8_t)(*str));
        str++;
    }
}

uint8_t USARTx_Read_Char(USART_REG* USARTx)
{
    while (!(USARTx->SR & (1UL << 5)))
    {
        // Poll until read is available
    }

    // Read the byte from the Data Register
    return (uint8_t)(USARTx->DR & 0xFFUL);
}


void I2C1_Start(void)
{
    I2C1->CR1 |= (1UL << 10); // Enable ACK
    I2C1->CR1 |= (1UL << 8);  // Generate START condition
    while (!(I2C1->SR1 & (1UL << 0))); // Poll until Start bit is generated (SB flag in SR1)
}

void I2C1_Stop(void)
{
    I2C1->CR1 |= (1UL << 9); // Generate STOP condition
}

void I2C1_Write_Address(uint8_t address, bool is_read)
{
    // Shift 7-bit address left by 1 and set the LSB for Read (1) or Write (0)
    uint8_t addr_byte = (address << 1) | (is_read ? 1 : 0);
    I2C1->DR = addr_byte;

    // Poll until Address is sent (ADDR flag in SR1)
    while (!(I2C1->SR1 & (1UL << 1)));

    // Clear ADDR flag by reading SR1 followed by SR2
    volatile uint32_t dummy = I2C1->SR1;
    dummy = I2C1->SR2;
    (void)dummy; // Suppress unused variable warning
}

void I2C1_Write_Data(uint8_t data)
{
    // Poll until Data Register Empty (TXE flag in SR1)
    while (!(I2C1->SR1 & (1UL << 7)));
    I2C1->DR = data;

    // Poll until Byte Transfer Finished (BTF flag in SR1)
    while (!(I2C1->SR1 & (1UL << 2)));
}

uint8_t I2C1_Read_Ack(void)
{
    I2C1->CR1 |= (1UL << 10); // Enable ACK bit

    // Poll until Receive Buffer Not Empty (RXNE flag in SR1)
    while (!(I2C1->SR1 & (1UL << 6)));

    return (uint8_t)(I2C1->DR & 0xFFUL);
}

uint8_t I2C1_Read_Nack(void)
{
    I2C1->CR1 &= ~(1UL << 10); // Clear ACK bit (NACK)
    
    I2C1_Stop(); // Generate STOP condition before reading last byte

    // Poll until Receive Buffer Not Empty (RXNE flag in SR1)
    while (!(I2C1->SR1 & (1UL << 6)));

    return (uint8_t)(I2C1->DR & 0xFFUL);
}


// Higher-level wrapper to write to an MPU6050 register
void MPU6050_Write_Reg(uint8_t dev_addr, uint8_t reg_addr, uint8_t data)
{
    I2C1_Start();
    I2C1_Write_Address(dev_addr, false); // Write mode
    I2C1_Write_Data(reg_addr);           // Target Register
    I2C1_Write_Data(data);               // Payload
    I2C1_Stop();
}

// Higher-level wrapper to read from an MPU6050 register
uint8_t MPU6050_Read_Reg(uint8_t dev_addr, uint8_t reg_addr)
{
    uint8_t value;

    // Step 1: Write target register address
    I2C1_Start();
    I2C1_Write_Address(dev_addr, false);
    I2C1_Write_Data(reg_addr);

    // Step 2: Repeated Start to switch to Read mode
    I2C1_Start();
    I2C1_Write_Address(dev_addr, true);

    // Step 3: Read single byte with NACK
    value = I2C1_Read_Nack();

    return value;
}


void MPU6050_Read_Accel(MPU6050_Accel_t *accel)
{
    uint8_t buffer[6];

    // 1. Send register address ACCEL_XOUT_H (0x3B)
    I2C1_Start();
    I2C1_Write_Address(MPU6050_ADDR, false); // false = Write
    I2C1_Write_Data(MPU6050_ACCEL_XOUT_H);

    // 2. Repeated start for reading data
    I2C1_Start();
    I2C1_Write_Address(MPU6050_ADDR, true);  // true = Read

    // 3. Burst read 6 consecutive bytes
    buffer[0] = I2C1_Read_Ack();
    buffer[1] = I2C1_Read_Ack();
    buffer[2] = I2C1_Read_Ack();
    buffer[3] = I2C1_Read_Ack();
    buffer[4] = I2C1_Read_Ack();
    buffer[5] = I2C1_Read_Nack();
    I2C1_Stop();

    // 4. Combine high and low bytes
    accel->x = (int16_t)((buffer[0] << 8) | buffer[1]);
    accel->y = (int16_t)((buffer[2] << 8) | buffer[3]);
    accel->z = (int16_t)((buffer[4] << 8) | buffer[5]);
}

void MPU6050_DLPF_Enbl(uint16_t Bw)
{
    uint8_t cfg;                                  // DLPF_CFG value to send to the sensor

    if      (Bw >= 260) cfg = 0;                  // 260 Hz
    else if (Bw >= 184) cfg = 1;                  // 184 Hz
    else if (Bw >= 94)  cfg = 2;                  // 94 Hz
    else if (Bw >= 44)  cfg = 3;                  // 44 Hz
    else if (Bw >= 21)  cfg = 4;                  // 21 Hz
    else if (Bw >= 10)  cfg = 5;                  // 10 Hz
    else                cfg = 6;                  // 5 Hz (also catches anything below 10)

    MPU6050_Write_Reg(MPU6050_ADDR, MPU6050_CONFIG, cfg);  // write over I2C, not into a local register
}