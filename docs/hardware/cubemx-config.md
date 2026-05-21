# STM32CubeMX Configuration — NUCLEO-F446RE

Reproduce every setting in STM32CubeMX 6.x to regenerate the HAL project.

---

## 1. Board Selection

- File > New Project > Board Selector
- Search: `NUCLEO-F446RE` → Select → Start Project
- When prompted "Initialize all peripherals with their default Mode?": **No**

---

## 2. Clock Configuration

**RCC tab (Pinout & Configuration):**
- High Speed Clock (HSE): `Crystal/Ceramic Resonator`

**Clock Configuration tab:**
- Input Frequency (HSE): `8 MHz` (onboard Nucleo crystal)
- PLL Source Mux: `HSE`
- PLLM: `4`, PLLN: `180`, PLLP: `2` → VCO = 360 MHz → SYSCLK = 180 MHz
- System Clock Mux: `PLLCLK`
- AHB Prescaler: `/1` → HCLK = **180 MHz**
- APB1 Prescaler: `/4` → PCLK1 = 45 MHz
- APB2 Prescaler: `/2` → PCLK2 = 90 MHz

---

## 3. USART1 — GPS (DMA, 9600 baud)

**Pinout & Configuration > Connectivity > USART1:**
- Mode: `Asynchronous`
- Baud Rate: `9600`
- Word Length: `8 Bits (including Parity)`
- Stop Bits: `1`
- Parity: `None`
- Data Direction: `Receive Only`
- Oversampling: `16 Samples`

**USART1 > DMA Settings tab:**
- Click `Add` → Select `USART1_RX`
- Direction: `Peripheral To Memory`
- Priority: `Low`
- Mode: `Circular`
- Data Width (Peripheral): `Byte`
- Data Width (Memory): `Byte`
- Increment Address (Memory): `checked`

**USART1 > NVIC Settings tab:**
- USART1 global interrupt: `Enabled` (needed for idle-line detection via `HAL_UARTEx_ReceiveToIdle_DMA`)

**Pins used:** PA10 (USART1_RX) — confirmed no conflict on Nucleo F446RE

---

## 4. USART2 — Debug / ST-LINK Virtual COM Port

**Pinout & Configuration > Connectivity > USART2:**
- Mode: `Asynchronous`
- Baud Rate: `115200`
- Word Length: `8 Bits`
- Stop Bits: `1`
- Parity: `None`
- Data Direction: `Transmit Only`

**Pins used:** PA2 (USART2_TX) — hardwired to ST-LINK on Nucleo, no UART RX needed for debug-only use

---

## 5. USART3 — ESP32 UART Link

**Pinout & Configuration > Connectivity > USART3:**
- Mode: `Asynchronous`
- Baud Rate: `115200`
- Word Length: `8 Bits`
- Stop Bits: `1`
- Parity: `None`
- Data Direction: `Transmit/Receive`

**USART3 > NVIC Settings tab:**
- USART3 global interrupt: `Enabled`

**Pins used:** PB10 (USART3_TX), PB11 (USART3_RX)

> **Note:** USART2 (PA2/PA3) is the ST-LINK virtual COM port — do NOT use it for ESP32. USART3 on PB10/PB11 is the correct choice.

---

## 6. I2C1 — MPU-6050 IMU

**Pinout & Configuration > Connectivity > I2C1:**
- Mode: `I2C`
- Speed Mode: `Fast Mode`
- Speed Frequency (KHz): `400`
- Rise Time (ns): `300`
- Fall Time (ns): `100`

**Pins used:** PB6 (I2C1_SCL), PB7 (I2C1_SDA)

---

## 7. FreeRTOS (CMSIS_V1)

**Pinout & Configuration > Middleware > FREERTOS:**
- Interface: `CMSIS_V1`

**Config parameters tab** (change from defaults):

| Parameter | Value |
|---|---|
| `configTOTAL_HEAP_SIZE` | `15360` (15 KB) |
| `configUSE_MUTEXES` | `1` |
| `configUSE_COUNTING_SEMAPHORES` | `1` |
| `configUSE_TIMERS` | `1` |
| `configTIMER_TASK_STACK_DEPTH` | `128` |

**Tasks and Queues tab:**
- Delete `defaultTask` — we create all tasks manually in `main.c`

> **Important:** FreeRTOS uses SysTick. CubeMX will warn about SysTick being used by both HAL and FreeRTOS. Set **HAL timebase source to TIM6** (or any free timer) in System Core > SYS > Timebase Source: `TIM6`.

---

## 8. IWDG — Independent Watchdog

**Pinout & Configuration > System Core > IWDG:**
- Activated: `checked`
- Prescaler: `IWDG_PRESCALER_32` (32 kHz LSI / 32 = 1 kHz clock)
- Reload: `4095` → timeout = 4095 ms ≈ **4.1 seconds**

---

## 9. Project Generation

**Project Manager tab:**
- Project Name: `asset-tracker-stm32`
- Project Location: `<repo>/firmware/stm32`
- Toolchain/IDE: `STM32CubeIDE`
- Linker Settings > Minimum Heap Size: `0x400`
- Linker Settings > Minimum Stack Size: `0x800`

Click **Generate Code**.

---

## 10. Post-Generation: Add CMSIS DSP Library

After opening the generated project in STM32CubeIDE:

1. **Project > Properties > C/C++ Build > Settings > MCU GCC Compiler > Preprocessor**
   - Add: `ARM_MATH_CM4`
   - Add: `__FPU_PRESENT=1`

2. **Project > Properties > C/C++ Build > Settings > MCU GCC Linker > Libraries**
   - Library search paths: add `${ProjDirPath}/Drivers/CMSIS/Lib/GCC`
   - Libraries: add `arm_cortexM4lf_math`

3. **Verify the CMSIS DSP header is reachable:**
   - `Drivers/CMSIS/DSP/Include/arm_math.h` should exist after code generation.
   - If missing, copy from STM32CubeMX installation:
     `<CubeMX>/repository/STM32Cube_FW_F4_Vx.x.x/Drivers/CMSIS/DSP/`

4. **Build > Build All.** Expected: 0 errors, 0 warnings (fresh project).

---

## 11. Wiring Reference

| Signal | STM32 Pin | Connects To |
|---|---|---|
| GPS UART RX (DMA) | PA10 (USART1_RX) | NEO-6M TX |
| Debug UART TX | PA2 (USART2_TX) | ST-LINK (auto) |
| ESP32 UART TX | PB10 (USART3_TX) | ESP32 GPIO16 (Serial2 RX) |
| ESP32 UART RX | PB11 (USART3_RX) | ESP32 GPIO17 (Serial2 TX) |
| IMU SDA | PB7 (I2C1_SDA) | MPU-6050 SDA |
| IMU SCL | PB6 (I2C1_SCL) | MPU-6050 SCL |

All logic levels: 3.3V. No level shifters required.
