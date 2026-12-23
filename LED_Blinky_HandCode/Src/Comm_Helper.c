#include<Comm_Helper.h>  // USART and MPU6050 helper declarations

void USARTx_Write_Char(USART_REG* USARTx, uint8_t Data)  // Send one byte over a USART
{
    while(!(USARTx->SR & (1UL << 7)))  // Wait while TXE (SR bit 7) is not set
    {
        // Poll until write is available
    }
    USARTx->DR = Data;  // Writing DR sends the byte

}

void USARTx_Write_Str(USART_REG* USARTx, const char *str)  // Send a text string over a USART
{
    while (*str)  // Continue until the end-of-string zero
    {
        USARTx_Write_Char(USARTx, (uint8_t)(*str));  // Send the current character
        str++;  // Move to the next character
    }
}

uint8_t USARTx_Read_Char(USART_REG* USARTx)  // Receive one byte over a USART
{
    while (!(USARTx->SR & (1UL << 5)))  // Wait while RXNE (SR bit 5) is not set
    {
        // Poll until read is available
    }

    // Read the byte from the Data Register
    return (uint8_t)(USARTx->DR & 0xFFUL);  // Return the low 8 bits of DR
}


void I2C1_Start(void)  // Send an I2C start condition
{
    I2C1->CR1 |= (1UL << 10); // Enable ACK
    I2C1->CR1 |= (1UL << 8);  // Generate START condition
    while (!(I2C1->SR1 & (1UL << 0))); // Poll until Start bit is generated (SB flag in SR1)
}

void I2C1_Stop(void)  // Send an I2C stop condition
{
    I2C1->CR1 |= (1UL << 9); // Generate STOP condition
}

void I2C1_Write_Address(uint8_t address, bool is_read)  // Send the 7-bit device address and the read/write bit
{
    // Shift 7-bit address left by 1 and set the LSB for Read (1) or Write (0)
    uint8_t addr_byte = (address << 1) | (is_read ? 1 : 0);  // Address shifted left by 1, last bit is 1 for read and 0 for write
    I2C1->DR = addr_byte;  // Writing DR sends the address byte

    // Poll until Address is sent (ADDR flag in SR1)
    while (!(I2C1->SR1 & (1UL << 1)));  // Wait for the ADDR flag (SR1 bit 1)

    // Clear ADDR flag by reading SR1 followed by SR2
    volatile uint32_t dummy = I2C1->SR1;  // Reading SR1 starts clearing ADDR
    dummy = I2C1->SR2;  // Reading SR2 finishes clearing ADDR
    (void)dummy; // Suppress unused variable warning
}

void I2C1_Write_Data(uint8_t data)  // Send one data byte over I2C
{
    // Poll until Data Register Empty (TXE flag in SR1)
    while (!(I2C1->SR1 & (1UL << 7)));  // Wait for TXE (SR1 bit 7)
    I2C1->DR = data;  // Writing DR sends the byte

    // Poll until Byte Transfer Finished (BTF flag in SR1)
    while (!(I2C1->SR1 & (1UL << 2)));  // Wait for BTF (SR1 bit 2)
}

uint8_t I2C1_Read_Ack(void)  // Read one byte and ACK it
{
    I2C1->CR1 |= (1UL << 10); // Enable ACK bit

    // Poll until Receive Buffer Not Empty (RXNE flag in SR1)
    while (!(I2C1->SR1 & (1UL << 6)));  // Wait for RXNE (SR1 bit 6)

    return (uint8_t)(I2C1->DR & 0xFFUL);  // Return the low 8 bits of DR
}

uint8_t I2C1_Read_Nack(void)  // Read the last byte and NACK it
{
    I2C1->CR1 &= ~(1UL << 10); // Clear ACK bit (NACK)
    
    I2C1_Stop(); // Generate STOP condition before reading last byte

    // Poll until Receive Buffer Not Empty (RXNE flag in SR1)
    while (!(I2C1->SR1 & (1UL << 6)));  // Wait for RXNE (SR1 bit 6)

    return (uint8_t)(I2C1->DR & 0xFFUL);  // Return the low 8 bits of DR
}


// Higher-level wrapper to write to an MPU6050 register
void MPU6050_Write_Reg(uint8_t dev_addr, uint8_t reg_addr, uint8_t data)  // Write one byte to an MPU6050 register
{
    I2C1_Start();  // Start condition
    I2C1_Write_Address(dev_addr, false); // Write mode
    I2C1_Write_Data(reg_addr);           // Target Register
    I2C1_Write_Data(data);               // Payload
    I2C1_Stop();  // Stop condition
}

// Higher-level wrapper to read from an MPU6050 register
uint8_t MPU6050_Read_Reg(uint8_t dev_addr, uint8_t reg_addr)  // Read one byte from an MPU6050 register
{
    uint8_t value;  // Holds the byte that is read

    // Step 1: Write target register address
    I2C1_Start();  // Start condition
    I2C1_Write_Address(dev_addr, false);  // Address the device in write mode
    I2C1_Write_Data(reg_addr);  // Send the register number to read

    // Step 2: Repeated Start to switch to Read mode
    I2C1_Start();  // Repeated start
    I2C1_Write_Address(dev_addr, true);  // Address the device in read mode

    // Step 3: Read single byte with NACK
    value = I2C1_Read_Nack();  // Read the byte and NACK it

    return value;  // Return the register value
}


void MPU6050_Read_Accel(MPU6050_Accel_t *accel)  // Read X, Y and Z accel in one burst
{
    uint8_t buffer[6];  // Six raw bytes: X high/low, Y high/low, Z high/low

    // 1. Send register address ACCEL_XOUT_H (0x3B)
    I2C1_Start();  // Start condition
    I2C1_Write_Address(MPU6050_ADDR, false); // false = Write
    I2C1_Write_Data(MPU6050_ACCEL_XOUT_H);  // Send the first accel register address

    // 2. Repeated start for reading data
    I2C1_Start();  // Repeated start
    I2C1_Write_Address(MPU6050_ADDR, true);  // true = Read

    // 3. Burst read 6 consecutive bytes
    buffer[0] = I2C1_Read_Ack();  // Read X high byte, ACK
    buffer[1] = I2C1_Read_Ack();  // Read X low byte, ACK
    buffer[2] = I2C1_Read_Ack();  // Read Y high byte, ACK
    buffer[3] = I2C1_Read_Ack();  // Read Y low byte, ACK
    buffer[4] = I2C1_Read_Ack();  // Read Z high byte, ACK
    buffer[5] = I2C1_Read_Nack();  // Read Z low byte, NACK to end the read
    I2C1_Stop();  // Stop condition

    // 4. Combine high and low bytes
    accel->x = (int16_t)((buffer[0] << 8) | buffer[1]);  // Join the X bytes into a signed 16-bit value
    accel->y = (int16_t)((buffer[2] << 8) | buffer[3]);  // Join the Y bytes into a signed 16-bit value
    accel->z = (int16_t)((buffer[4] << 8) | buffer[5]);  // Join the Z bytes into a signed 16-bit value
}
