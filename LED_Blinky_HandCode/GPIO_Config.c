#include<GPIO_Config.h>

void GPIO_Init(void)
{
    GPIO_OutputSet(PB0,LOW_SPEED,O_PUSH_PULL);
    GPIO_OutputSet(PB1,LOW_SPEED,O_PUSH_PULL);
    GPIO_InputSet(PB2,LOW_SPEED,PULL_DOWN);
    GPIO_DefaultSet(PB3);
    GPIO_DefaultSet(PB4);
    GPIO_DefaultSet(PB5);
    GPIO_DefaultSet(PB6);
    GPIO_DefaultSet(PB7);
    GPIO_DefaultSet(PB8);
    GPIO_DefaultSet(PB9);
    GPIO_DefaultSet(PB10);
    GPIO_DefaultSet(PB11);
    GPIO_DefaultSet(PB12);
    GPIO_DefaultSet(PB13);
    GPIO_DefaultSet(PB14);
    GPIO_DefaultSet(PB15);

}