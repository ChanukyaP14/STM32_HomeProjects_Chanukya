#include <RCC_Config.h>
#include <SysTick_Config.h>
#include <GPIO_Config.h>
#include <GPIO_Helper.h>
#include <Comm_Config.h>
#include <Comm_Helper.h>
#include <SimulinkLogic_Robot.h>

#define GEAR_RATIO 150
#define PI 31416
#define WHEEL_RADIUS 17
#define G_ACC 16384

#define PI_F 3.14159265f
#define WHEEL_RADIUS_F 17.0f

// Dummy boot entry point the startup script is searching for
void SystemInit(void)
{
	SCB_CPACR |= CPACR_CP10_CP11_FULL; /* enable the FPU */
	__asm volatile("dsb");
	__asm volatile("isb");
}

uint8_t Cnt = 0;
int main(void)
{
	MPU6050_Accel_t accel_data;
	char usart_buf1[64];
	char usart_buf2[128];
	char usart_buf3[128];
	char usart_buf4[64];
	/* Initialise everything and get things ready bruvvv*/
	RCC_Init();					 // Initialie clock and configure system clock
	OneMs_Interrupt_Init(TICKS); // 1 ms interrupt
	GPIO_Init();				 // Initialise GPIOs
	Comm_Init(); // Initialise comms

	/*
	// /* ---- TEMP: motor ramp test, remove after ---- */
	// Motor_SetDir(MOTOR1, MOTOR_FWD);
	// Motor_SetDir(MOTOR2, MOTOR_FWD);

	// for (uint8_t cycle = 0; cycle < 5; cycle++)
	// {
	// 	/* Accelerate: 0.0 -> 1.0 */
	// 	for (uint8_t i = 0; i <= 50; i++)
	// 	{
	// 		float cmd = (float)i / 50.0f;
	// 		Motor_SetCommand(MOTOR1, cmd);
	// 		Motor_SetCommand(MOTOR2, cmd);
	// 		Delay_msec(40);
	// 	}
	// 	/* Decelerate: 1.0 -> 0.0 */
	// 	for (uint8_t i = 50; i > 0; i--)
	// 	{
	// 		float cmd = (float)(i - 1) / 50.0f;
	// 		Motor_SetCommand(MOTOR1, cmd);
	// 		Motor_SetCommand(MOTOR2, cmd);
	// 		Delay_msec(40);
	// 	}
	// }

	// /* Trial at 0.2f for 5 s, then stop */
	// Motor_SetCommand(MOTOR1, 0.2f);
	// Motor_SetCommand(MOTOR2, 0.2f);
	// Delay_msec(5000);
	// Motor_SetCommand(MOTOR1, 0.0f);
	// Motor_SetCommand(MOTOR2, 0.0f);
	// /* ---- END TEMP ---- */

	USARTx_Write_Str(USART2, "\r\n--- Shuru ho gya haiii ---\r\n");
	Enable_I2C1();

	SimulinkLogic_Robot_initialize(); // Init the Simulink logic

	USARTx_Write_Str(USART2, "Initializing MPU6050...\r\n");

	// Wake up MPU6050 (default comes up in sleep mode)
	MPU6050_Write_Reg(MPU6050_ADDR, MPU6050_PWR_MGMT_1, 0x00);

	// Verify connection by reading WHO_AM_I register
	uint8_t who_am_i = MPU6050_Read_Reg(MPU6050_ADDR, MPU6050_WHO_AM_I);

	if (who_am_i == 0x68)
	{
		USARTx_Write_Str(USART2, "MPU6050 Connected Successfully! ID: 0x68\r\n");
	}
	else
	{
		USARTx_Write_Str(USART2, "MPU6050 Communication Failed!\r\n");
	}
	/* Loop function - Do whatever you want yo!*/
	while (1)
	{
		USARTx_Write_Str(USART2, "\r\n--- Wapas aaya hu bhai ---\r\n");
		Cnt++;

		// 1. Read MPU6050 Accel Values
		if (who_am_i == 0x68)
		{
			MPU6050_Read_Accel(&accel_data);

			// Format data into string buffer and stream via USART2
			snprintf(usart_buf1, sizeof(usart_buf1), "ACCEL -> X: %d | Y: %d | Z: %d\r\n", accel_data.x, accel_data.y, accel_data.z);
			USARTx_Write_Str(USART2, usart_buf1);
		}
		const uint16_t sample_interval = 10; /* 10 milliseconds */
		const uint16_t motor_ppr = 11;		 /* 11 PPR encoder */

		/* 1. ACTUAL 10ms DELAY to let encoder pulses accumulate in hardware counters */
		Delay_msec(10);

		/* 2. Read Motor 1 */
		uint8_t directionA = Get_Motor_Direction(MOTOR1);
		int32_t speed_rpmA = Get_MotorSpeed_RPM(MOTOR1, sample_interval, motor_ppr) / GEAR_RATIO;
		float rpmA_f = Get_MotorSpeed_RPM_F(MOTOR1, sample_interval, motor_ppr) / GEAR_RATIO; /* GEAR_RATIO as 150.0f */
		float speedA_f = rpmA_f * 2.0f * PI_F * WHEEL_RADIUS_F / 60.0f;						  /* mm/s */
		int32_t speedA_int = (int32_t)(((int64_t)speed_rpmA * 2LL * PI * WHEEL_RADIUS) / 600000LL);

		/* 3. Read Motor 2 */
		uint8_t directionB = Get_Motor_Direction(MOTOR2);
		int32_t speed_rpmB = Get_MotorSpeed_RPM(MOTOR2, sample_interval, motor_ppr) / GEAR_RATIO;
		float rpmB_f = Get_MotorSpeed_RPM_F(MOTOR2, sample_interval, motor_ppr) / GEAR_RATIO;
		float speedB_f = rpmB_f * 2.0f * PI_F * WHEEL_RADIUS_F / 60.0f; /* mm/s */
		int32_t speedB_int = (int32_t)(((int64_t)speed_rpmB * 2LL * PI * WHEEL_RADIUS) / 600000LL);

		/* 4. Format Output Buffers */
		if (directionA == 0)
		{
			snprintf(usart_buf2, sizeof(usart_buf2), "DirectionA: Reverse, SpeedA_int %ld RPM, SpeedA_f %.2f RPM\r\n", speedA_int, speedA_f);
		}
		else
		{
			snprintf(usart_buf2, sizeof(usart_buf2), "DirectionA: Forward, SpeedA_int %ld RPM, SpeedA_f %.2f RPM\r\n", speedA_int, speedA_f);
		}

		if (directionB == 0)
		{
			snprintf(usart_buf3, sizeof(usart_buf3), "DirectionB: Forward, SpeedB_int %ld RPM, SpeedB_f %.2f RPM\r\n", speedB_int, speedB_f);
		}
		else
		{
			snprintf(usart_buf3, sizeof(usart_buf3), "DirectionB: Reverse, SpeedB_int %ld RPM, SpeedB_f %.2f RPM\r\n", speedB_int, speedB_f);
		}

		/* 5. Transmit via USART */
		USARTx_Write_Str(USART2, usart_buf2);
		USARTx_Write_Str(USART2, usart_buf3);
		Delay_msec(50);
		if ((msCounter / 3000) % 2)
		{
			Motor_SetDir(MOTOR1, MOTOR_FWD);
			Motor_SetDir(MOTOR2, MOTOR_FWD);
		}
		else
		{
			Motor_SetDir(MOTOR1, MOTOR_REV);
			Motor_SetDir(MOTOR2, MOTOR_REV);
		}
		PeriodicCaller();
		// snprintf(usart_buf4, sizeof(usart_buf4), "Motor1:	%d, \r\n Motor2:	%d", SimulinkLogic_Robot_Y.Req_M1,SimulinkLogic_Robot_Y.Req_M2);
		USARTx_Write_Str(USART2, "Cycle Complete!\r\n\n\n");
	}
}
