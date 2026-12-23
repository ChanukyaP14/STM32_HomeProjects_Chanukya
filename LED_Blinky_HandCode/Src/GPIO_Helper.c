#include <GPIO_Helper.h>  // GPIO helper declarations and motor pin names

void GPIO_Write(GPIO_TypeDef* GPIOx, uint8_t pin, bool value) // Currently only GPIOB. Can scale it higher in GPIO_Config.h
{
    if(!value)  // Value is 0 so the pin must be driven low
    {
        GPIOx->BSRR = 1UL << (16U + pin);  // BSRR upper half (bits 16-31) resets the pin to 0
    }
    else  // Value is 1 so the pin must be driven high
    {
        GPIOx->BSRR = 1UL << pin;  // BSRR lower half (bits 0-15) sets the pin to 1
    }
}
void GPIO_Toggle(GPIO_TypeDef* GPIOx, uint8_t pin) // Currently only GPIOB. Can scale it higher in GPIO_Config.h
{
        GPIOx->ODR ^= (1UL << pin);  // XOR flips the pin's output bit
}
bool GPIO_Read(GPIO_TypeDef* GPIOx, uint8_t pin) // Currently only GPIOB. Can scale it higher in GPIO_Config.h
{
    return (bool)((GPIOx->IDR & (1UL << pin)) >> pin);  // Mask the pin's input bit and shift it down to 0 or 1
}

bool Get_Motor_Direction (uint8_t Motor)  // Returns the encoder counter's DIR bit for a motor
{
    if(!Motor)  // Motor 0 (MOTOR1) selected
    {
        return (uint8_t)((TIM2->CR1 >> 4) & 0x01UL);  // TIM2 CR1 bit 4 (DIR): 0 = counting up, 1 = counting down
    }
    else  // Otherwise motor 1 (MOTOR2)
    {
         return (uint8_t)((TIM3->CR1 >> 4) & 0x01UL); //Change to TIM3 when Motor2 is also used
    }
}

int32_t Get_MotorSpeed_RPM(uint8_t Motor, uint16_t sample_time_ms, uint16_t encoder_ppr)  // Speed in whole RPM from the encoder tick change since the last call
{
    /* Separate previous count registers for each motor */
    static int32_t prev_count_m1 = 0;  // Last TIM2 count, kept between calls (motor 1)
    static int32_t prev_count_m2 = 0;  // Last TIM3 count, kept between calls (motor 2)
    
    int32_t current_count = 0;  // Count read this call
    int32_t delta_ticks = 0;  // Ticks moved since the last call

    if (Motor == 0) /* MOTOR1 -> TIM2 (32-bit Timer) */
    {
        current_count = (int32_t)TIM2->CNT;  // Read the 32-bit TIM2 counter
        delta_ticks = current_count - prev_count_m1;  // Ticks since the last call (signed)
        prev_count_m1 = current_count;  // Save this count for next time
    }
    else /* MOTOR2 -> TIM3 (16-bit Timer) */
    {
        /* Cast to int16_t so 16-bit rollover at 65535 is handled naturally */
        int16_t count16 = (int16_t)TIM3->CNT;  // Read the 16-bit TIM3 counter as signed
        int16_t prev16  = (int16_t)prev_count_m2;  // Previous count as signed 16-bit

        delta_ticks = (int32_t)(count16 - prev16);  // 16-bit subtraction handles the wrap at 65535
        prev_count_m2 = (int32_t)count16;  // Save this count for next time
    }

    /* Absolute delta for magnitude */
    if (delta_ticks < 0) {  // Negative means counting down
        delta_ticks = -delta_ticks;  // Use the size only, direction comes from DIR
    }

    /* Total encoder transitions in 1 full revolution (4x mode) */
    uint32_t total_pulses_per_rev = (uint32_t)encoder_ppr * 4U;  // Ticks per wheel-shaft turn at 4x: PPR x 4

    /* Avoid division by zero */
    uint32_t denominator = total_pulses_per_rev * (uint32_t)sample_time_ms;  // Ticks per turn times the time in ms
    if (denominator == 0) return 0;  // Return 0 instead of dividing by zero

    /* Calculate RPM using 64-bit intermediate math to prevent overflow before division */
    int32_t rpm = (int32_t)(((int64_t)delta_ticks * 60000LL) / denominator);  // RPM = ticks x 60000 / (ticks per turn x ms), in 64-bit to avoid overflow

    return rpm;  // Hand back the RPM
}


float Get_MotorSpeed_RPM_F(uint8_t Motor, float sample_time_ms, uint16_t encoder_ppr)  // Same as above but returns a float RPM and takes the time as float
{
    /* Own previous-count registers, independent of Get_MotorSpeed_RPM() */
    static int32_t prev_count_m1 = 0;  // Last TIM2 count (motor 1), separate from the int version
    static int32_t prev_count_m2 = 0;  // Last TIM3 count (motor 2), separate from the int version

    int32_t current_count = 0;  // Count read this call
    int32_t delta_ticks = 0;  // Ticks moved since the last call

    if (Motor == 0) /* MOTOR1 -> TIM2 (32-bit Timer) */
    {
        current_count = (int32_t)TIM2->CNT;  // Read the 32-bit TIM2 counter
        delta_ticks = current_count - prev_count_m1;  // Ticks since the last call (signed)
        prev_count_m1 = current_count;  // Save this count for next time
    }
    else /* MOTOR2 -> TIM3 (16-bit Timer) */
    {
        int16_t count16 = (int16_t)TIM3->CNT;  // Read the 16-bit TIM3 counter as signed
        int16_t prev16  = (int16_t)prev_count_m2;  // Previous count as signed 16-bit

        delta_ticks = (int32_t)(count16 - prev16);  // 16-bit subtraction handles the wrap at 65535
        prev_count_m2 = (int32_t)count16;  // Save this count for next time
    }

    if (delta_ticks < 0) {  // Negative means counting down
        delta_ticks = -delta_ticks;  // Use the size only
    }

    float total_pulses_per_rev = (float)encoder_ppr * 4.0f;   /* 4x mode */

    float denominator = total_pulses_per_rev * sample_time_ms;  // Ticks per turn times the time in ms
    if (denominator <= 0.0f) return 0.0f;  // Return 0 instead of dividing by zero

    return ((float)delta_ticks * 60000.0f) / denominator;  // RPM = ticks x 60000 / (ticks per turn x ms)
}

void Motor_SetDir(uint8_t Motor, Motor_Dir dir)  // Set the L298N direction pins for a motor
{
    uint8_t a = (Motor == MOTOR1) ? M1_IN1 : M2_IN3;  // Pin for IN1 (motor 1) or IN3 (motor 2)
    uint8_t b = (Motor == MOTOR1) ? M1_IN2 : M2_IN4;  // Pin for IN2 (motor 1) or IN4 (motor 2)
    uint32_t set = 0, clr = 0;  // Bits to set high and bits to set low

    if      (dir == MOTOR_FWD) { set = (1UL << a); clr = (1UL << b); }  // Forward: a high, b low
    else if (dir == MOTOR_REV) { set = (1UL << b); clr = (1UL << a); }  // Reverse: b high, a low
    else                       { clr = (1UL << a) | (1UL << b); }  // Stop: both low

    GPIOC->BSRR = set | (clr << 16UL);  // One BSRR write sets the 'set' bits and resets the 'clr' bits
}

/* Plain 0-100% duty on TIM1: CH1 (PA8, ENA) for motor 1, CH2 (PA9, ENB) for motor 2 */
void Motor_SetDuty(uint8_t Motor, uint8_t percent)  // Set PWM duty (0-100 %) for a motor
{
    if (percent > 100U) percent = 100U;                 /* clamp */

    uint32_t ccr = ((uint32_t)percent * (TIM1->ARR + 1UL)) / 100UL;  // CCR = percent x (ARR + 1) / 100

    if (Motor == MOTOR1) TIM1->CCR1 = ccr;  // Motor 1 uses TIM1 channel 1 (PA8)
    else                 TIM1->CCR2 = ccr;  // Motor 2 uses TIM1 channel 2 (PA9)
}

#define MOTOR_MIN_DUTY_PCT  38U   /* ~7000/18000 working floor, retune after floor tests */

/* cmd: 0.0 to 1.0 from the controller. 0 stays off, anything above jumps past the deadband */
void Motor_SetCommand(uint8_t Motor, float cmd)  // Turn a 0.0-1.0 command into a duty above the deadband
{
    if (cmd <= 0.0f)  // Zero or negative command
    {
        Motor_SetDuty(Motor, 0U);  // Duty 0 means motor off
        return;  // Nothing more to do
    }
    if (cmd > 1.0f) cmd = 1.0f;  // Cap the command at 1.0

    float duty = (float)MOTOR_MIN_DUTY_PCT + (100.0f - (float)MOTOR_MIN_DUTY_PCT) * cmd;  // Map 0..1 onto 38..100 %
    Motor_SetDuty(Motor, (uint8_t)(duty + 0.5f));  // Round to the nearest percent and apply
}