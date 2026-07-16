#include<Comm_Config.h>

void USARTx_Write_Char(USART_REG* USARTx, uint8_t Data);
void USARTx_Write_Str(USART_REG* USARTx, const char *str);
uint8_t USARTx_Read_Char(USART_REG* USARTx);