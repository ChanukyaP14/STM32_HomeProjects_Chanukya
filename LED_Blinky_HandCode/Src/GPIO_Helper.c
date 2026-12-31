#include <GPIO_Helper.h>

void GPIO_Write(GPIO_TypeDef* GPIOx, uint8_t pin, bool value) // Currently only GPIOB. Can scale it higher in GPIO_Config.h
{
    if(!value)
    {
        GPIOx->BSRR = 1UL << (16U + pin);
    }
    else
    {
        GPIOx->BSRR = 1UL << pin;
    }
}
void GPIO_Toggle(GPIO_TypeDef* GPIOx, uint8_t pin) // Currently only GPIOB. Can scale it higher in GPIO_Config.h
{
        GPIOx->ODR ^= (1UL << pin);
}
bool GPIO_Read(GPIO_TypeDef* GPIOx, uint8_t pin) // Currently only GPIOB. Can scale it higher in GPIO_Config.h
{
    return (bool)((GPIOx->IDR & (1UL << pin)) >> pin);
}

bool Get_Motor_Direction (uint8_t Motor)
{
    if(!Motor)
    {
        return (uint8_t)((TIM2->CR1 >> 4) & 0x01UL);
    }
    else
    {
         return (uint8_t)((TIM3->CR1 >> 4) & 0x01UL); //Change to TIM3 when Motor2 is also used
    }
}

int32_t Get_MotorSpeed_RPM(uint8_t Motor, uint16_t sample_time_ms, uint16_t encoder_ppr)
{
    /* Separate previous count registers for each motor */
    static int32_t prev_count_m1 = 0;
    static int32_t prev_count_m2 = 0;
    
    int32_t current_count = 0;
    int32_t delta_ticks = 0;

    if (Motor == 0) /* MOTOR1 -> TIM2 (32-bit Timer) */
    {
        current_count = (int32_t)TIM2->CNT;
        delta_ticks = current_count - prev_count_m1;
        prev_count_m1 = current_count;
    }
    else /* MOTOR2 -> TIM3 (16-bit Timer) */
    {
        /* Cast to int16_t so 16-bit rollover at 65535 is handled naturally */
        int16_t count16 = (int16_t)TIM3->CNT;
        int16_t prev16  = (int16_t)prev_count_m2;

        delta_ticks = (int32_t)(count16 - prev16);
        prev_count_m2 = (int32_t)count16;
    }

    /* Absolute delta for magnitude */
    if (delta_ticks < 0) {
        delta_ticks = -delta_ticks;
    }

    /* Total encoder transitions in 1 full revolution (4x mode) */
    uint32_t total_pulses_per_rev = (uint32_t)encoder_ppr * 4U;

    /* Avoid division by zero */
    uint32_t denominator = total_pulses_per_rev * (uint32_t)sample_time_ms;
    if (denominator == 0) return 0;

    /* Calculate RPM using 64-bit intermediate math to prevent overflow before division */
    int32_t rpm = (int32_t)(((int64_t)delta_ticks * 60000LL) / denominator);

    return rpm;
}


float Get_MotorSpeed_RPM_F(uint8_t Motor, float sample_time_ms, uint16_t encoder_ppr)
{
    /* Own previous-count registers, independent of Get_MotorSpeed_RPM() */
    static int32_t prev_count_m1 = 0;
    static int32_t prev_count_m2 = 0;

    int32_t current_count = 0;
    int32_t delta_ticks = 0;

        if (Motor == 0) /* MOTOR1 -> TIM2 (32-bit Timer) */
    {
        uint32_t cnt32 = TIM2->CNT;                                        // read the 32-bit counter
        delta_ticks = (int32_t)(cnt32 - (uint32_t)prev_count_m1);          // unsigned subtract wraps correctly, then view as signed
        prev_count_m1 = (int32_t)cnt32;                                    // remember this reading
    }
    else /* MOTOR2 -> TIM3 (16-bit Timer) */
    {
        uint16_t cnt16  = (uint16_t)TIM3->CNT;                             // read the 16-bit counter
        uint16_t prev16 = (uint16_t)prev_count_m2;                         // previous reading
        delta_ticks = (int32_t)(int16_t)(uint16_t)(cnt16 - prev16);        // truncate to 16 bits first, then sign it: a wrap becomes a small +/- number
        prev_count_m2 = (int32_t)cnt16;                                    // remember this reading
    }

    if (delta_ticks < 0) {
        delta_ticks = -delta_ticks;
    }

    float total_pulses_per_rev = (float)encoder_ppr * 4.0f;   /* 4x mode */

    float denominator = total_pulses_per_rev * sample_time_ms;
    if (denominator <= 0.0f) return 0.0f;

    return ((float)delta_ticks * 60000.0f) / denominator;
}

void Motor_SetDir(uint8_t Motor, Motor_Dir dir)
{
    uint8_t a = (Motor == MOTOR1) ? M1_IN1 : M2_IN3;
    uint8_t b = (Motor == MOTOR1) ? M1_IN2 : M2_IN4;
    uint32_t set = 0, clr = 0;

    if      (dir == MOTOR_FWD) { set = (1UL << a); clr = (1UL << b); }
    else if (dir == MOTOR_REV) { set = (1UL << b); clr = (1UL << a); }
    else                       { clr = (1UL << a) | (1UL << b); }

    GPIOC->BSRR = set | (clr << 16UL);
}

/* Plain 0-100% duty on TIM1: CH1 (PA8, ENA) for motor 1, CH2 (PA9, ENB) for motor 2 */
void Motor_SetDuty(uint8_t Motor, uint8_t percent)
{
    if (percent > 100U) percent = 100U;                 /* clamp */

    uint32_t ccr = ((uint32_t)percent * (TIM1->ARR + 1UL)) / 100UL;

    if (Motor == MOTOR1) TIM1->CCR1 = ccr;
    else                 TIM1->CCR2 = ccr;
}

#define MOTOR_MIN_DUTY_PCT  38U   /* ~7000/18000 working floor, retune after floor tests */

/* cmd: 0.0 to 1.0 from the controller. 0 stays off, anything above jumps past the deadband */
void Motor_SetCommand(uint8_t Motor, float cmd)
{
    if (cmd <= 0.0f)
    {
        Motor_SetDuty(Motor, 0U);
        return;
    }
    if (cmd > 1.0f) cmd = 1.0f;

    float duty = (float)MOTOR_MIN_DUTY_PCT + (100.0f - (float)MOTOR_MIN_DUTY_PCT) * cmd;
    Motor_SetDuty(Motor, (uint8_t)(duty + 0.5f));
}