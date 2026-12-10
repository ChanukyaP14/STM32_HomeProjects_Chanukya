# STM32 Home Projects: bare-metal traction-control robot (Nucleo-F446RE)

A hands-on firmware project to build embedded depth from the ground up: it starts with CubeMX-generated LED blinky code and moves to **hand-written, register-level C** (no HAL) for clocks, GPIO, USART, I2C, SysTick, encoder timers and an MPU6050, then plugs in a **Simulink / Embedded Coder** traction-control model for a two-motor differential-drive robot.

- **Board:** NUCLEO-F446RE (STM32F446RET6, Cortex-M4F, 180 MHz)
- **Actuators and sensors:** 2x N20 12 V gear motors with quadrature encoders (150:1 gear, 11 PPR), MPU6050 IMU, L298N dual H-bridge
- **Tooling:** STM32CubeIDE (managed build, ST-LINK), STM32CubeMX for the first two projects, MATLAB/Simulink with Embedded Coder for the control model
- **References used:** RM0390 (reference manual), UM1724 (Nucleo-64 user manual)
- **History covered here:** 41 commits, 28 Jun 2026 to 19 Aug 2026

> **Where the latest code lives.** All work after 15 Jul 2026 is on the branch **`LED_Blinky_Basic`** (last commit `51cbb40`, 19 Aug 2026). `main` only contains the first two pull requests. Merge `LED_Blinky_Basic` into `main` when you want `main` to show the real project.

---

## 1. Repository layout

| Folder | What it is | Built with |
|---|---|---|
| `LED_Blinky_Basic_WS/LED_Blinky_Basic/` | First project. Three LEDs on PB0, PB1, PB3 and a button on PB2 with pull-down. | CubeMX + HAL |
| `Establish_I2C/` | HAL-based I2C test: reads the MPU6050 WHO_AM_I register (0x75, expects 0x68), wakes it by writing 0x00 to PWR_MGMT_1 (0x6B). | CubeMX + HAL |
| **`LED_Blinky_HandCode/`** | **The main project.** Everything written by hand at register level, plus the generated Simulink code. | Hand-written C |
| `.gitignore` | Repo ignore file. | |

Note: `Establish_I2C/.metadata/` and the `Debug/` folders (`*.cyclo`, `*.list`, `*.mk`) are committed. They are IDE and build output and could be added to `.gitignore`.

---

## 2. Hardware architecture

### 2.1 Block diagram

Solid lines are built and working. Dotted lines are planned and not yet wired or coded.

```mermaid
flowchart TB
    PC["Laptop<br/>serial terminal, CubeIDE"]
    subgraph NUC["NUCLEO-F446RE"]
        STL["ST-LINK V2-1<br/>debug + virtual COM port"]
        MCU["STM32F446RET6<br/>Cortex-M4F, 180 MHz"]
        STL -->|"SWD"| MCU
        STL <-->|"USART2 PA2, PA3"| MCU
    end
    PC <-->|"USB"| STL
    MPU["MPU6050 IMU"] <-->|"I2C1 PB6 SCL, PB7 SDA"| MCU
    E1["Motor 1 encoder"] -->|"TIM2 PA0, PA1"| MCU
    E2["Motor 2 encoder"] -->|"TIM3 PA6, PA7"| MCU
    MCU -.->|"planned: PA8 ENA, PA9 ENB PWM<br/>PC7, PC8, PC9, PC5 direction"| DRV["L298N dual H-bridge"]
    DRV --> M1["Motor 1<br/>N20, 150:1"]
    DRV --> M2["Motor 2<br/>N20, 150:1"]
    M1 --- E1
    M2 --- E2
    BAT["Battery, 8xAA series, about 12 V<br/>planned: switch + 1000 uF"] --> DRV
    MCU -.->|"planned: PA12 TX, PA11 RX"| CA["SN65HVD230<br/>CAN node A"]
    CA <-.->|"CANH, CANL<br/>120 ohm at each end"| CB["SN65HVD230<br/>CAN node B"]
    CB <-.->|"GPIO21 TX, GPIO22 RX"| ESP["ESP32 devkit<br/>CAN node B"]
    ESP -.->|"USB"| PC
```

### 2.2 Components and interfaces

| Block | Interface to the MCU | Pins | Status |
|---|---|---|---|
| NUCLEO-F446RE (STM32F446RET6, 512 KB flash, 128 KB RAM) | n/a | n/a | Working |
| ST-LINK V2-1 (on the Nucleo) | SWD for flashing and debug; USART2 as a virtual COM port | PA2 TX, PA3 RX | Working, 115200 8N1 |
| MPU6050 IMU | I2C1, 100 kHz, address 0x68 | PB6 SCL, PB7 SDA | Working (WHO_AM_I and accel burst read) |
| Motor 1 encoder | TIM2 quadrature, 32-bit | PA0, PA1 | Working |
| Motor 2 encoder | TIM3 quadrature, 16-bit | PA6, PA7 | Working |
| L298N dual H-bridge | PWM on ENA/ENB, direction on IN1 to IN4 | PA8, PA9, PC7, PC8, PC9, PC5 | Bench-tested on its own (both directions, jumper wires, 8 Dec). **Not yet driven from the Nucleo.** |
| 2x N20 gear motors, 12 V, 150:1, 11 PPR encoders | via L298N OUT1/OUT2 (motor 1), OUT3/OUT4 (motor 2) | | Spin from the L298N bench test |
| Battery | 8x AA in one series holder (about 12 V) | | In use. A switch is still to be bought. |
| CAN node A: SN65HVD230 | CAN1 TX/RX | PA12, PA11 | Parts in hand, not wired |
| CAN node B: SN65HVD230 + ESP32 devkit | ESP32 TWAI | GPIO21 TX, GPIO22 RX | Parts in hand, not wired |

### 2.3 Power and ground

| Rail | Source | Feeds | Notes |
|---|---|---|---|
| USB 5 V | Laptop | Nucleo (and the ESP32 over its own cable) | The only supply for the logic side. |
| 3.3 V | Nucleo 3V3 pin | MPU6050, both encoders, SN65HVD230 boards | |
| Motor supply (VMS) | 8xAA pack, about 12 V, through a switch (planned) | L298N +12V terminal | **1000 uF** capacitor across +12V and GND, stripe to GND. The L298N drops about 2 V, so the motors see about 10 V at full duty. |
| L298N logic 5 V | Nucleo 5V pin | L298N 5V terminal | **Remove the 5V-EN jumper**, otherwise two supplies feed that pin. |
| Enables | PWM from PA8/PA9 | ENA, ENB | **Remove the ENA and ENB jumpers**, otherwise the PWM does nothing. |
| Ground | Common node | Battery minus, L298N GND, Nucleo GND | All grounds must be tied. |
| Motor noise | 0.1 uF ceramic across each motor's two terminals | | Still to be bought and fitted. |

No battery switch yet, so power the motors off by pulling a cell. Keep the L298N board off the bare metal chassis.

### 2.4 Mechanics

Red perforated metal chassis with two side brackets and wheels, a rear support ball (three-point contact), the two N20 motors under the deck, the Nucleo raised on a cardboard box, the MPU6050 on a small yellow breadboard, and the L298N at the front. The 3D layout in the CAN wiring page follows this, with a few guessed positions.

---

## 3. Software architecture

### 3.1 Layered view

The firmware is a **bare-metal super-loop** (no RTOS) with five layers. Each layer only calls downwards.

```mermaid
flowchart TB
    subgraph BOOT["Startup"]
        SU["startup_stm32f446retx.s<br/>vector table, Reset_Handler, calls SystemInit then main"]
    end
    subgraph APP["Application layer"]
        MAIN["main.c<br/>init, super-loop, unit conversion, USART logging"]
        MODEL["SimulinkLogic_Robot.c<br/>generated control model: PeriodicCaller"]
    end
    subgraph SVC["Helper layer"]
        GH["GPIO_Helper.c<br/>GPIO read/write/toggle, direction, RPM"]
        CH["Comm_Helper.c<br/>USART write/read, I2C transfers, MPU6050 access"]
    end
    subgraph DRV["Driver and config layer"]
        RCC["RCC_Config.c<br/>PLL, bus prescalers, flash latency"]
        ST["SysTick_Config.c<br/>1 ms tick, msCounter, Delay_msec"]
        GC["GPIO_Config.c<br/>pin modes, TIM2/TIM3 encoder setup"]
        CC["Comm_Config.c<br/>USART2 and I2C1 setup"]
    end
    subgraph REG["Register definition layer"]
        HW["HW_Reg_Data.h, GPIO_Config.h, RCC_Config.h,<br/>Comm_Config.h, SysTick_Config.h<br/>base addresses and register structs"]
    end
    BOOT --> APP
    APP --> SVC
    APP --> DRV
    SVC --> REG
    DRV --> REG
```

### 3.2 Modules

| Module | Responsibility | Main functions |
|---|---|---|
| `main.c` | Init order, the loop, speed unit conversion, serial output | `main`, dummy `SystemInit` |
| `RCC_Config` | 180 MHz clock, APB1 45 MHz, APB2 90 MHz, flash wait states | `RCC_Init`, `SysClck_Cfg` |
| `SysTick_Config` | 1 ms time base and blocking delay | `OneMs_Interrupt_Init`, `SysTick_Handler`, `Delay_msec` |
| `GPIO_Config` | Pin mode helpers, GPIO init, encoder timers | `GPIO_Init`, `GPIO_EncoderSet`, `GPIO_OutputSet`, `GPIO_InputSet`, `GPIO_SetMode_I2C`, `TIM2_Config`, `TIM3_Config` |
| `GPIO_Helper` | Pin read/write/toggle, encoder direction and speed | `GPIO_Write`, `GPIO_Toggle`, `GPIO_Read`, `Get_Motor_Direction`, `Get_MotorSpeed_RPM` |
| `Comm_Config` | Serial and I2C peripherals | `Comm_Init`, `Enable_USART2`, `Enable_I2C1` |
| `Comm_Helper` | Byte and string I/O, I2C transactions, IMU | `USARTx_Write_Char/Str`, `USARTx_Read_Char`, `I2C1_*`, `MPU6050_Read_Reg`, `MPU6050_Write_Reg`, `MPU6050_Read_Accel` |
| `SimulinkLogic_Robot` | Generated control model (filter, PID, accel rotation) | `SimulinkLogic_Robot_initialize`, `PeriodicCaller` |

### 3.3 Execution model

- **One interrupt only:** `SysTick_Handler` increments `msCounter` every 1 ms. Timer interrupts are disabled (`DIER = 0`), and USART and I2C are **polled**.
- **Blocking calls:** `Delay_msec`, every USART write and every I2C transfer wait in a loop.
- **Loop timing:** the main loop is not periodic. One pass takes more than 60 ms (a 10 ms delay, a 50 ms delay, an I2C read and several USART prints at 115200 baud).
- **Shared state:** `msCounter` is the only variable shared with an ISR. The speed code keeps previous counts in `static` variables inside `Get_MotorSpeed_RPM`.
- **Memory:** code runs from flash (`STM32F446RETX_FLASH.ld`); there is a RAM-only linker script too. No dynamic allocation is used by your code.

### 3.4 Data flow

Solid arrows are what the code does today. Dotted arrows are planned.

```mermaid
flowchart TB
    E["Encoders"] --> T["TIM2 / TIM3<br/>CNT registers"]
    T --> R["Get_MotorSpeed_RPM<br/>delta counts to RPM"]
    R --> M["main.c<br/>divide by 150, linear speed"]
    I["MPU6050"] --> A["MPU6050_Read_Accel<br/>int16 X, Y, Z"]
    A --> M
    M --> U["USART2<br/>serial output"]
    M -.->|"planned: Enc_M1, Enc_M2,<br/>In_Accel_X, Y, Z"| SU["SimulinkLogic_Robot_U"]
    SU -.-> P["PeriodicCaller<br/>(called today, inputs not wired)"]
    P -.-> SY["SimulinkLogic_Robot_Y<br/>Req_M1, Req_M2"]
    SY -.->|"planned"| PW["TIM1 PWM duty"]
    PW -.-> L["L298N"]
    L -.-> MO["Motors"]
    MO -.-> E
```

### 3.5 Target architecture (planned)

| Part | Plan |
|---|---|
| Fixed-rate tick | A 1 ms timer tick (SysTick or a basic timer) drives the control cycle: read encoder deltas, compute float RPM, fill `SimulinkLogic_Robot_U`, run the model step, write `Req_M1` and `Req_M2` to the PWM duty. If the step does not fit in the 1 ms budget, run it from a flag in the main loop instead. Measure the step with the DWT cycle counter. |
| Main loop | Low-rate work only: serial logging, MPU6050 reads, CAN messages. |
| FPU | Enabled in `SystemInit()` before any float code runs. |
| CAN | bxCAN at 500 kbit/s with an acceptance filter, an RX interrupt feeding a lock-free ring buffer, and a small periodic TX table. |
| Safety | Duty cap, and zero PWM if the model output or the encoders look wrong. |

### 3.6 Coding conventions in the project

- Peripherals are accessed through your own register structs and base addresses, not CMSIS or HAL.
- Pin and mode choices are enums (`GPIO_Speed`, `GPIO_PullMode`, `GPIO_OutputType`) and `PA0`..`PB15` macros.
- GPIO and the communication peripherals each have a `_Config` file (setup) and a `_Helper` file (use), with a header for each.
- Bit positions are written as `(1UL << n)` with a comment saying which register field it is.

---

## 4. `LED_Blinky_HandCode`: how it is organised

```
LED_Blinky_HandCode/
  Src/
    main.c                  application: init sequence and the main loop
    RCC_Config.c            180 MHz system clock (PLL), bus prescalers, flash latency
    SysTick_Config.c        1 ms tick, msCounter, Delay_msec()
    GPIO_Config.c           GPIO mode helpers, GPIO_Init(), TIM2/TIM3 encoder setup
    GPIO_Helper.c           GPIO_Write/Toggle/Read, motor direction and RPM calculation
    Comm_Config.c           USART2 setup (115200 8N1) and I2C1 setup (100 kHz)
    Comm_Helper.c           USART write/read, I2C start/stop/read/write, MPU6050 access
    SimulinkLogic_Robot.c   generated Embedded Coder code (PeriodicCaller, initialize)
    rt_nonfinite.c          generated support file
    syscalls.c, sysmem.c    newlib stubs
  Inc/                      matching headers + HW_Reg_Data.h (base addresses, MPU6050 constants)
  Startup/startup_stm32f446retx.s    reset handler and vector table
  STM32F446RETX_FLASH.ld / _RAM.ld   linker scripts
```

The code sets up its own register structs (`GPIO_TypeDef`, `RCC_TypeDef`, `TIM_TypeDef`, `USART_REG`, `I2C_REG`, `FLASH_TypeDef`, `SysTick_TypeDef`) instead of using the CMSIS headers. `SystemInit()` in `main.c` is a **dummy** (empty) so the startup file has something to call.

### 4.1 Startup sequence (`main.c`)

1. `RCC_Init()` sets the system clock to 180 MHz.
2. `OneMs_Interrupt_Init(TICKS)` starts SysTick at 1 ms (`TICKS` = 180000).
3. `GPIO_Init()` enables the GPIOA/GPIOB clocks, configures the encoder pins and timers, and parks the other GPIOB pins.
4. `Comm_Init()` starts USART2 and prints `--- Shuru ho gya haiii ---`.
5. `Enable_I2C1()` starts I2C1 on PB6/PB7.
6. `SimulinkLogic_Robot_initialize()` initialises the generated model.
7. The MPU6050 is woken up and WHO_AM_I is checked (0x68 means connected).

### 4.2 Main loop (`main.c`)

Each pass, in order:

1. Print `--- Wapas aaya hu bhai ---` and increment a counter.
2. Read the MPU6050 accelerometer (X, Y, Z raw int16) and print `ACCEL -> X | Y | Z`.
3. `Delay_msec(10)`.
4. For motor 1 and motor 2: read direction and speed, convert to wheel speed, print `DirectionA/B` and `SpeedA/B`.
5. `Delay_msec(50)`.
6. `PeriodicCaller()` runs one step of the Simulink model.
7. Print `Cycle Complete!`.

---

## 5. Peripherals and clocks

### 5.1 Clock tree (`RCC_Config.c`)

| Item | Setting | Result |
|---|---|---|
| Source | HSE, PLLSRC bit set | |
| PLLM / PLLN / PLLP | 8 / 360 / 2 | 8 MHz / 8 x 360 / 2 = **180 MHz** SYSCLK |
| AHB (HPRE) | /1 | 180 MHz |
| APB1 (PPRE1) | /4 | **45 MHz** (the max) |
| APB2 (PPRE2) | /2 | **90 MHz** |
| Flash | 5 wait states, prefetch + I-cache + D-cache on | |
| SysTick | processor clock, reload = 180000 - 1 | **1 ms** tick |

### 5.2 Pin map: implemented in code

| Pin | Function | Notes |
|---|---|---|
| PA2 / PA3 | USART2 TX / RX (AF7) | ST-LINK virtual COM port, **115200 8N1** (BRR = 24 mantissa, 7 fraction for 45 MHz) |
| PB6 / PB7 | I2C1 SCL / SDA (AF4) | open-drain, pull-up, MPU6050 at 0x68, **100 kHz** standard mode (CCR = 225, TRISE = 46) |
| PA0 / PA1 | TIM2 CH1 / CH2 (AF1) | **Motor 1 encoder**, 32-bit timer, encoder mode 3 (x4) |
| PA6 / PA7 | TIM3 CH1 / CH2 (AF2) | **Motor 2 encoder**, 16-bit timer, encoder mode 3 (x4) |
| PB0, PB1, PB3 / PB2 | LEDs / button | used in the two early projects. The latest `GPIO_Init()` parks PB0 to PB5 and PB8 to PB15 as analog. |

### 5.3 Pin map: planned, **not yet in the code**

From the wiring sheet (`Traction_Control_Project.xlsx`) and the CAN wiring page:

| L298N pin | Nucleo pin | Role |
|---|---|---|
| ENA | PA8 (TIM1_CH1) | motor 1 PWM |
| IN1 / IN2 | PC7 / PC8 | motor 1 direction |
| IN3 / IN4 | PC9 / PC5 | motor 2 direction |
| ENB | PA9 (TIM1_CH2) | motor 2 PWM |
| 5V, GND | Nucleo 5V, GND | logic supply and common ground |

CAN (planned): PA12 CAN1_TX and PA11 CAN1_RX to an SN65HVD230 transceiver, 500 kbit/s, an ESP32 as the second node.

### 5.4 Encoder and speed maths (`GPIO_Helper.c`, `main.c`)

- Encoder: **11 PPR** per channel, x4 decoding, so **44 counts per motor-shaft revolution**. With the **150:1** gear, 6600 counts per wheel revolution.
- `Get_MotorSpeed_RPM(motor, sample_ms, ppr)` reads the timer count, takes the delta since the previous call (the TIM3 delta is handled as int16 so the 16-bit rollover is correct), and returns `delta x 60000 / (ppr x 4 x sample_ms)`, an **integer**.
- `main.c` divides that by `GEAR_RATIO` (150) with integer division, then converts to a linear speed: `rpm x 2 x PI x WHEEL_RADIUS / 600000`, with `PI` = 31416 (pi x 10^4) and `WHEEL_RADIUS` = 17.
- Direction comes from bit 4 (DIR) of `TIMx->CR1`. Motor B's printed labels are the opposite way round to motor A's, presumably because of the mirrored mounting.

### 5.5 MPU6050 (`Comm_Helper.c`)

Polling I2C (no interrupts, no DMA). `MPU6050_Read_Accel()` writes the register address 0x3B, does a repeated start, and burst-reads 6 bytes (X, Y, Z, high byte first). Raw values are `int16`; at the default +/-2 g range, 1 g = 16384 (`G_ACC`).

---

## 6. Simulink integration

`SimulinkLogic_Robot.c/.h` (plus `_private.h`, `_types.h`, `rtmodel.h`, `rtwtypes.h`, `rt_nonfinite.c/.h`) were exported from Simulink with Embedded Coder on 17 Aug 2026. The model uses a function-call task, `PeriodicCaller()`, plus `SimulinkLogic_Robot_initialize()`.

| Direction | Signal | Type |
|---|---|---|
| In | `In_Accel_X` | `real_T` |
| In | `In_Accel_Y`, `In_Accel_Z` | `real32_T` |
| In | `Enc_M1`, `Enc_M2` | `real_T` |
| Out | `Req_M1`, `Req_M2` | `real32_T` |

Tunables in the generated code include `Kp`, `Ki`, `Kd`, `LowPass_Gain`, `LowPass_TimeConst` and `Theta`. The model rotates the accelerometer Y and Z values by the constant angle `Theta` using `cosf` and `sinf`, so the build needs **libm**.

**Current state:** `PeriodicCaller()` is called from the main loop, but the input structure `SimulinkLogic_Robot_U` is never filled in `main.c`, and `Req_M1`/`Req_M2` are not used to drive anything yet (see section 9).

---

## 7. Build and flash

- Open `LED_Blinky_HandCode` in **STM32CubeIDE** (`.project`, `.cproject`, `LED_Blinky_HandCode.launch` for the ST-LINK debug config).
- Startup and linker files are in the project (`startup_stm32f446retx.s`, `STM32F446RETX_FLASH.ld`).
- Floating point is configured for **`-mfpu=fpv4-sp-d16 -mfloat-abi=hard`** in both Debug and Release.
- Link the math library (`m`) for `sinf`/`cosf`.
- Open a serial terminal on the ST-LINK virtual COM port at **115200, 8N1** to see the output.

Expected output, roughly:

```
--- Shuru ho gya haiii ---
Initializing MPU6050...
MPU6050 Connected Successfully! ID: 0x68
--- Wapas aaya hu bhai ---
ACCEL -> X: ... | Y: ... | Z: ...
DirectionA: Forward, SpeedA ... RPM
DirectionB: Reverse, SpeedB ... RPM
Cycle Complete!
```

---

## 8. Development history (what each commit did)

Dates are commit dates. "[WORKING]" is a tag you put in the message when something was verified on hardware.

### Phase 1: CubeMX/HAL basics (28 Jun to 30 Jun)

| Commit | Date | What happened |
|---|---|---|
| `2a9f90e` | 28 Jun | Repo created. `.gitignore`. |
| `7d27830` | 28 Jun | First LED blinky, generated by CubeMX and flashed from CubeIDE. |
| `857fa5e` | 28 Jun | Added PB2 as a GPIO input; studied what CubeMX changes in the generated files. Blink logic depends on the input. |
| `a727cf1` | 28 Jun | Set PB2 to **pull-down** by default. This fixed erratic blinking from a floating input. |
| `151bae8` | 28 Jun | Extended to three LEDs (PB0, PB1, PB3). |
| `924341f` | 29 Jun | PR #1 merged (`LED_Blinky_Basic`). |
| `be1d5b0` | 30 Jun | **I2C established** with the HAL (`Establish_I2C`): MPU6050 WHO_AM_I read. |

### Phase 2: from-scratch clock, GPIO and delay (8 Jul to 15 Jul)

| Commit | Date | What happened |
|---|---|---|
| `177d0e0` | 8 Jul | GPIO settings written from scratch in C (`GPIO_Config.h`). |
| `2f53d24` | 8 Jul | `GPIO_Config.c` created with an init function. |
| `440ef71` | 9 Jul | RCC clock-enable as a function. `HW_Reg_Data.h` created for register addresses. |
| `effa431` | 10 Jul | Started `RCC_Config` for the system clock. |
| `f22d561` | 10 Jul | System clock and PLL configuration completed. |
| `6a15240` | 11 Jul | Flash register details and an enum added. |
| `3742383` | 12 Jul | Started the 1 ms SysTick interrupt for delays. |
| `8539950` | 12 Jul | `main.c` added, fixes to existing files. |
| `ef07acc` | 12 Jul | `Delay_msec()` added. |
| `d681a54` | 12 Jul | GPIO helpers: read, write, toggle. |
| `f514e93` | 12 Jul | Helper fixes. Vector table still missing before flashing. |
| `97a89ff` | 12 Jul | **Folder restructure** into `Inc/`, `Src/`, `Startup/`; startup file, `syscalls.c` and `sysmem.c` added. First project setup attempt. |
| `8e516ce` | 13 Jul | Fixes while trying to get a clean build. |
| `051c198` | 13 Jul | **First working and flashing hand-coded build.** |
| `c0acec7` | 14 Jul | GPIO settings scaled up to all GPIO ports. |
| `ec8e8d6` | 14 Jul | [WORKING] Helper fixes and a clean build. |
| `29161e1` | 15 Jul | PR #2 merged into `main`. This is the last commit on `main`. |

### Phase 3: USART and I2C by hand (15 Jul to 23 Jul)

| Commit | Date | What happened |
|---|---|---|
| `c012a20` | 15 Jul | USART2 configuration (`Comm_Config`). |
| `9dbf327` | 16 Jul | USART read and write helpers. |
| `7e1a9cf` | 16 Jul | Small bug fixes in the helpers. |
| `7e76542` | 16 Jul | [WORKING] **USART2 working.** Baud-rate register corrected from 8.11 (16 MHz assumption) to **24.7 for 115200 at 45 MHz**; the 9600 setting changed to 293.0. Test sends a counter byte. |
| `fb6763b` | 22 Jul | I2C1 enable and helper functions (start, stop, address, read, write). |
| `74f6290` | 22 Jul | [WORKING] Clean build with I2C code. |
| `e374b11` | 23 Jul | [WORKING] **MPU6050 test**: `MPU6050_Read_Accel()` burst read of 6 bytes and the `MPU6050_Accel_t` struct. |

### Phase 4: encoders, motors and speed (1 Aug to 5 Aug)

| Commit | Date | What happened |
|---|---|---|
| `20ef920` | 1 Aug | **TIM2 configured** as an encoder interface; one N20 encoder read for speed and direction and sent over USART. |
| `a244140` | 1 Aug | Error fixes. |
| `df72c00` | 1 Aug | [WORKING] Direction and speed capture. RPM changed from a **float** calculation to a pure **integer** calculation (`delta x 60000 / (PPR x 4 x ms)`), and the print cast to int, because printing the float version was corrupting the output. |
| `8603e5d` | 3 Aug | **TIM3** and its GPIO config added for the second motor. |
| `18f7719` | 3 Aug | Working, but motor issues. Loop delay changed from 100 ms to 1000 ms. |
| `dede7d0` | 3 Aug | [WORKING] **Major bug fixes**: TIM2's clock was being enabled with the TIM3 bit (APB1ENR bit 1); it now uses bit 0. `GPIO_EncoderSet()` now takes the alternate-function number and the port (AF1 for TIM2, AF2 for TIM3). Timer interrupts disabled. Forward and reverse both work on both motors. |
| `89c29f2` | 4 Aug | [WORKING] Gear ratio (150) added. |
| `553b67e` | 5 Aug | [WORKING] Conversion to linear speed added (radius 17, pi scaled by 10^4). |

### Phase 5: Simulink integration (17 Aug to 19 Aug)

| Commit | Date | What happened |
|---|---|---|
| `8a3818a` | 17 Aug | Simulink robot logic **exported to C** and added (`SimulinkLogic_Robot.*`, `rt*` files). |
| `51cbb40` | 19 Aug | Model integrated into `main.c`: `SimulinkLogic_Robot_initialize()` and `PeriodicCaller()` called, output display code added. **Latest commit.** |

---

## 9. Known issues and gaps (found by reading the code)

1. **FPU is never enabled in hardware.** `SystemInit()` is empty, so `CPACR` (0xE000ED88, bits 20 to 23) is not set. The build already uses the hard-float ABI, so the first float instruction can cause a UsageFault. This is the likely reason float RPM printing broke in `df72c00`. **Fix:** set `CPACR |= 0xF << 20` in `SystemInit()`, then `dsb` and `isb`.
2. **Speed sample time is wrong.** `Get_MotorSpeed_RPM(..., 10, ...)` assumes 10 ms between calls, but the loop spends well over 60 ms (two delays, MPU read, USART prints). The reported speed is therefore several times too high. **Fix:** time the sample with `msCounter` or call from a fixed timer tick.
3. **Speed is integer.** RPM is divided by `GEAR_RATIO` with integer division. Make it float once the FPU works.
4. **Printed label vs unit.** The value labelled "RPM" is a **linear speed** (unit follows `WHEEL_RADIUS`; the commit says m/s, but 17 would be mm if it is a 17 mm radius). Confirm the unit and fix the label.
5. **Simulink inputs are never set.** `In_Accel_X/Y/Z`, `Enc_M1` and `Enc_M2` stay at zero, so the model runs on zeros. `Req_M1`/`Req_M2` are not used, and the string `usart_buf4` is formatted but never sent.
6. **Model step rate.** `PeriodicCaller()` runs once per slow main-loop pass, not at a fixed rate. Move it to a fixed timer tick (the project plan uses 1 ms) and measure its cycle count with the DWT counter.
7. **PWM is not implemented.** `TIM_TypeDef` stops at `ARR`; there is no `CCRx` or `BDTR`, and TIM1 is not defined. TIM1 also needs **MOE (BDTR bit 15)** set before the outputs work.
8. **Direction pins** PC7, PC8, PC9 and PC5 are not configured, and the GPIOC clock is never enabled in `GPIO_Init()`.
9. **Clock details worth checking.** `SysClck_Cfg()` sets HSEON but does not wait for HSERDY or set the bypass bit, and the **overdrive mode is not enabled**, which the F446 needs above 168 MHz. It works on your board, but this is outside the guaranteed range.
10. **I2C is polling with no timeouts.** If the MPU6050 is missing or the bus hangs, the loops wait forever.
11. **Header hygiene.** `RCC_Config.h`, `SysTick_Config.h`, `GPIO_Helper.h` and `HW_Reg_Data.h` have no include guards.

---

## 10. Roadmap

1. Enable the FPU in `SystemInit()`, then make RPM a float and print floats (or scaled integers).
2. Fix the speed sample timing; move to a fixed timer tick.
3. Configure the direction GPIOs, then TIM1 PWM (20 kHz on PA8/PA9) for the L298N. Check the open-loop speed vs duty.
4. Feed encoder RPM (and accel) into `SimulinkLogic_Robot_U` and write `Req_M1`/`Req_M2` to the PWM duty: **closed-loop speed control**, with a logged step response.
5. Measure the model step with the DWT cycle counter and record Flash and RAM.
6. Add CAN (bxCAN, 500 kbit/s): silent loopback first, then a real two-node bus with an ESP32.
7. Optional: IMU slip estimate and logging.
