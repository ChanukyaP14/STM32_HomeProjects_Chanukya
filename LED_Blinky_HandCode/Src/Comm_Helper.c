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