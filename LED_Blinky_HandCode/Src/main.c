#include <RCC_Config.h>  // Clock setup API (RCC_Init)
#include <SysTick_Config.h>  // SysTick 1 ms tick API (OneMs_Interrupt_Init, msCounter, Delay_msec)
#include <GPIO_Config.h>  // GPIO and timer config API (GPIO_Init, TIM structs)
#include <GPIO_Helper.h>  // Motor helpers (speed, direction, duty, command)
#include <Comm_Config.h>  // USART2 and I2C comm init
#include <Comm_Helper.h>  // USART write helpers and MPU6050 driver
#include <SimulinkLogic_Robot.h>  // Simulink-generated model (inputs/outputs, PeriodicCaller)

#define GEAR_RATIO 150  // Motor gearbox ratio 150:1
#define PI 31416  // Integer pi x10000 (old, unused)
#define WHEEL_RADIUS 17  // Wheel radius as integer in mm (old, unused)
#define G_ACC 16384  // 1 g in raw MPU6050 counts at +-2 g (old, unused)
#define ACCEL_MS2_PER_LSB  (9.80665f / 16384.0f)   /* ±2 g range: 16384 counts = 1 g */
#define MOTOR_PPR 11		 /* 11 PPR encoder */
#define PI_F 3.14159265f  // Pi as a float for the speed formula
#define WHEEL_RADIUS_F 17.0f  // Wheel radius in mm as float

// Dummy boot entry point the startup script is searching for
void SystemInit(void)  // Startup code calls this before main()
{
	SCB_CPACR |= CPACR_CP10_CP11_FULL; /* enable the FPU */
	__asm volatile("dsb");  // Data synchronization barrier after enabling FPU
	__asm volatile("isb");  // Instruction synchronization barrier so the FPU is usable
}

uint8_t Cnt = 0;  // Loop pass counter (just incremented, not read elsewhere)
int main(void)  // Program entry point
{
	MPU6050_Accel_t accel_data;  // Holds the latest raw X/Y/Z accel readings
	char usart_buf1[64];  // Text buffer for the accel line
	char usart_buf2[128];  // Text buffer for motor A speed line
	char usart_buf3[128];  // Text buffer for motor B speed line
	char usart_buf4[64];  // Text buffer for the Req line
	/* Initialise everything and get things ready bruvvv*/
	RCC_Init();					 // Initialie clock and configure system clock
	OneMs_Interrupt_Init(TICKS); // 1 ms interrupt
	GPIO_Init();				 // Initialise GPIOs
	Comm_Init(); // Initialise comms

	USARTx_Write_Str(USART2, "\r\n--- Shuru ho gya haiii ---\r\n");  // Boot banner on the serial terminal
	Enable_I2C1();  // Turn on I2C1 (PB6/PB7) for the MPU6050

	SimulinkLogic_Robot_initialize(); // Init the Simulink logic

	USARTx_Write_Str(USART2, "Initializing MPU6050...\r\n");  // Print progress to the serial terminal

	// Wake up MPU6050 (default comes up in sleep mode)
	MPU6050_Write_Reg(MPU6050_ADDR, MPU6050_PWR_MGMT_1, 0x00);  // Write 0 to PWR_MGMT_1 to wake the MPU6050 from sleep

	// Verify connection by reading WHO_AM_I register
	uint8_t who_am_i = MPU6050_Read_Reg(MPU6050_ADDR, MPU6050_WHO_AM_I);  // Read WHO_AM_I to check the sensor responds

	if (who_am_i == 0x68)  // 0x68 is the expected MPU6050 ID
	{
		USARTx_Write_Str(USART2, "MPU6050 Connected Successfully! ID: 0x68\r\n");  // Report a good connection
	}
	else  // Wrong or no ID
	{
		USARTx_Write_Str(USART2, "MPU6050 Communication Failed!\r\n");  // Report the failure
	}
	/* Loop function - Do whatever you want yo!*/
	uint32_t SimulinkLogic_LastRun = msCounter;   /* inside main, just before while(1) */
	/* before while(1), next to SimulinkLogic_LastRun */
	uint32_t SpeedLastRead = msCounter;  // Time of the last speed read, in ms
	float Req_M1_Loc = 0.0f;  // Latest motor 1 request from the model (0..1)
	float Req_M2_Loc = 0.0f;  // Latest motor 2 request from the model (0..1)
	Motor_SetDir(MOTOR1, MOTOR_FWD);  // Motor 1 direction pins set to forward
	Motor_SetDir(MOTOR2, MOTOR_FWD);  // Motor 2 direction pins set to forward
	while (1)  // Main loop, runs forever
	{
		USARTx_Write_Str(USART2, "\r\n--- Wapas aaya hu bhai ---\r\n");  // Print a marker at the start of each pass
		Cnt++;  // Count loop passes

		// 1. Read MPU6050 Accel Values
		if (who_am_i == 0x68)  // Only read the sensor if it was detected
		{
			MPU6050_Read_Accel(&accel_data);  // Read raw accel X/Y/Z into accel_data

			// Format data into string buffer and stream via USART2
			snprintf(usart_buf1, sizeof(usart_buf1), "ACCEL -> X: %d | Y: %d | Z: %d\r\n", accel_data.x, accel_data.y, accel_data.z);  // Format the accel values into the text buffer
			USARTx_Write_Str(USART2, usart_buf1);  // Send the accel line over USART2
		}

		/* 1. ACTUAL 10ms DELAY to let encoder pulses accumulate in hardware counters */
		Delay_msec(10);  // Wait 10 ms so encoder pulses accumulate
		/* inside the loop, right before reading motor 1 (after the Delay_msec(10)) */
		uint32_t now   = msCounter;  // Current time in ms
		uint32_t dt_ms = now - SpeedLastRead;  // Time since the previous speed read, in ms
		SpeedLastRead  = now;  // Remember this read time for next pass
		/* 2. Read Motor 1 */
		uint8_t directionA = Get_Motor_Direction(MOTOR1);  // Read motor A counter DIR bit (0 = up, 1 = down)
		float speedA_f = Get_MotorSpeed_RPM_F(MOTOR1, dt_ms, MOTOR_PPR)* 2.0f * PI_F * WHEEL_RADIUS_F / (60.0f * GEAR_RATIO * 1000); /* GEAR_RATIO as 150.0f */					  /* mm/s */

		/* 3. Read Motor 2 */
		uint8_t directionB = Get_Motor_Direction(MOTOR2);  // Read motor B counter DIR bit
		float speedB_f = Get_MotorSpeed_RPM_F(MOTOR2, dt_ms, MOTOR_PPR)* 2.0f * PI_F * WHEEL_RADIUS_F / (60.0f * GEAR_RATIO * 1000);  // Motor B speed in m/s from RPM, wheel radius and gear ratio

		/* 4. Format Output Buffers */
		if (directionA == 0)  // DIR bit 0 is labelled Reverse for motor A
		{
			snprintf(usart_buf2, sizeof(usart_buf2), "DirectionA: Reverse, SpeedA_f %.3f m/s\r\n", speedA_f);  // Format A line as Reverse with speed
		}
		else  // Otherwise motor A is forward
		{
			snprintf(usart_buf2, sizeof(usart_buf2), "DirectionA: Forward, SpeedA_f %.3f m/s\r\n", speedA_f);  // Format A line as Forward with speed
		}

		if (directionB == 0)  // DIR bit 0 is labelled Forward for B (opposite of A, B is mounted mirrored)
		{
			snprintf(usart_buf3, sizeof(usart_buf3), "DirectionB: Forward, SpeedB_f %.3f m/s\r\n", speedB_f);  // Format B line as Forward with speed
		}
		else  // Otherwise motor B is reverse
		{
			snprintf(usart_buf3, sizeof(usart_buf3), "DirectionB: Reverse, SpeedB_f %.3f m/s\r\n",speedB_f);  // Format B line as Reverse with speed
		}

		/* 5. Transmit via USART */
		USARTx_Write_Str(USART2, usart_buf2);  // Send the motor A line
		USARTx_Write_Str(USART2, usart_buf3);  // Send the motor B line
		Delay_msec(50);  // Wait 50 ms before the next step
		Motor_SetCommand(MOTOR1, 0.4f);  // Test: drive motor 1 at a fixed 0.4 command
		Motor_SetCommand(MOTOR2, 0.4f);  // Test: drive motor 2 at a fixed 0.4 command
		if((msCounter - SimulinkLogic_LastRun) >= MODEL_TS_ms)   // Run the model once every MODEL_TS_ms (100 ms)
		{	
			SimulinkLogic_Robot_U.Enc_M1 = speedA_f;  // Feed motor A speed (m/s) to the model
			SimulinkLogic_Robot_U.Enc_M2 = speedB_f;  // Feed motor B speed (m/s) to the model
			SimulinkLogic_Robot_U.In_Accel_X = accel_data.x * ACCEL_MS2_PER_LSB;  // Feed accel X in m/s^2 to the model
			SimulinkLogic_Robot_U.In_Accel_Y = accel_data.y * ACCEL_MS2_PER_LSB;  // Feed accel Y in m/s^2 to the model
			SimulinkLogic_Robot_U.In_Accel_Z = accel_data.z * ACCEL_MS2_PER_LSB;  // Feed accel Z in m/s^2 to the model
			PeriodicCaller();  // Run one step of the model
			Req_M1_Loc = SimulinkLogic_Robot_Y.Req_M1;  // Save the model's motor 1 request
			Req_M2_Loc = SimulinkLogic_Robot_Y.Req_M2;  // Save the model's motor 2 request
			SimulinkLogic_LastRun = msCounter;  // Remember when the model last ran
		}
		snprintf(usart_buf4, sizeof(usart_buf4), "Req M1 = %.3f, Req M2 = %.3f \r\n", Req_M1_Loc, Req_M2_Loc);  // Format the Req values into the text buffer
		USARTx_Write_Str(USART2, usart_buf4);  // Send the Req line
		// snprintf(usart_buf4, sizeof(usart_buf4), "Motor1:	%d, \r\n Motor2:	%d", SimulinkLogic_Robot_Y.Req_M1,SimulinkLogic_Robot_Y.Req_M2);
		USARTx_Write_Str(USART2, "Cycle Complete!\r\n\n\n");  // Mark the end of this loop pass
	}
}
