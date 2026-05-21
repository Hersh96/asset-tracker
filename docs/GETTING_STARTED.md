# Getting Started — IoT Asset Tracker with Edge Motion Intelligence

This guide walks you through everything from buying parts to seeing live GPS telemetry on your Grafana dashboard. No prior embedded experience assumed — every step is explained.

---

## 1. What You Need

### Hardware (required)

| Part | Where to buy | Cost (approx) |
|---|---|---|
| STM32 Nucleo-F446RE | [Mouser](https://www.mouser.com/ProductDetail/STMicroelectronics/NUCLEO-F446RE) / [DigiKey](https://www.digikey.com) | ~$15 |
| ESP32 DevKit v1 (38-pin) | Amazon / AliExpress | ~$8 |
| NEO-6M GPS module (with antenna) | Amazon / AliExpress | ~$10 |
| MPU-6050 IMU breakout board | Amazon / AliExpress | ~$4 |
| Breadboard (830-tie) | Amazon | ~$6 |
| Dupont jumper wires (male-to-male + male-to-female) | Amazon | ~$5 |
| USB-A to Mini-B cable (for Nucleo) | Amazon | ~$5 |
| USB-A to Micro-B cable (for ESP32) | Amazon | ~$5 |

### Software (free)

| Tool | Download | What it's for |
|---|---|---|
| STM32CubeIDE | [st.com/stm32cubeide](https://www.st.com/en/development-tools/stm32cubeide.html) | Compile and flash STM32 firmware |
| STM32CubeMX | Bundled with CubeIDE | Configure peripherals (UART, I2C, FreeRTOS) |
| VS Code + PlatformIO extension | [platformio.org](https://platformio.org/install/ide?install=vscode) | Compile and flash ESP32 firmware |
| Docker Desktop | [docker.com/get-started](https://www.docker.com/get-started/) | Run the backend stack (Mosquitto, InfluxDB, Grafana) |
| Git | [git-scm.com](https://git-scm.com/downloads) | Clone the repo |

---

## 2. Wiring the Hardware

All logic levels are 3.3V on both the STM32 Nucleo and ESP32. No level shifters needed.

### 2a. MPU-6050 IMU → STM32

| MPU-6050 Pin | STM32 Nucleo Pin | Notes |
|---|---|---|
| VCC | 3V3 | Use Nucleo's 3.3V rail |
| GND | GND | Any GND pin |
| SDA | PB7 (I2C1 SDA) | CN7 pin 21 |
| SCL | PB6 (I2C1 SCL) | CN7 pin 19 |

### 2b. NEO-6M GPS → STM32

| NEO-6M Pin | STM32 Nucleo Pin | Notes |
|---|---|---|
| VCC | 3V3 | |
| GND | GND | |
| TX | PA10 (USART1_RX) | CN7 pin 33 — GPS transmits, STM32 receives |
| RX | Leave unconnected | We only receive from GPS |

> **Important:** The NEO-6M needs a clear view of the sky (or a window) to get a GPS fix. Indoors it will not lock. The LED on the module blinks once per second when it has a fix.

### 2c. STM32 ↔ ESP32 UART

| Signal | STM32 Nucleo Pin | ESP32 Pin | Notes |
|---|---|---|---|
| UART TX (STM32 sends) | PB10 (USART3_TX) | GPIO16 (RX2) | Nucleo CN10 pin 25 |
| UART RX (STM32 receives) | PB11 (USART3_RX) | GPIO17 (TX2) | Nucleo CN10 pin 26 |
| GND | GND | GND | **Must share ground** |

### 2d. OTA Control (ESP32 → STM32)

| Signal | STM32 Nucleo Pin | ESP32 Pin | Notes |
|---|---|---|---|
| BOOT0 | BOOT0 (CN7 pin 7) | GPIO4 | Used to enter STM32 bootloader |
| NRST | NRST (CN7 pin 14) | GPIO5 | Reset line |

> **Tip:** You only need BOOT0/NRST wired if you plan to use the STM32 OTA feature. For basic operation (telemetry + Grafana), these can be left unconnected.

---

## 3. Set Up the Backend (Docker)

The backend runs entirely on your PC/laptop. You need Docker Desktop installed and running.

```bash
# 1. Clone the repo
git clone https://github.com/hersh96/asset-tracker.git
cd asset-tracker

# 2. Start the full stack
cd infra
docker compose up -d
```

Wait about 30 seconds for all containers to initialise, then check they are running:

```bash
docker compose ps
```

You should see four services: `mosquitto`, `influxdb`, `node-red`, `grafana` — all **Up**.

**Open the dashboards:**
- Grafana: [http://localhost:3000](http://localhost:3000) → login: `admin` / `admin`
- InfluxDB: [http://localhost:8086](http://localhost:8086) → login: `admin` / `adminpassword`
- Node-RED: [http://localhost:1880](http://localhost:1880)

### 3a. Configure Node-RED (one-time)

Node-RED bridges MQTT → InfluxDB. You need to configure the InfluxDB v2 credentials in the UI once:

1. Open [http://localhost:1880](http://localhost:1880)
2. You will see a flow: **mqtt in → json → influxdb out**
3. Double-click the **influxdb out** node
4. Click the pencil icon next to the server field
5. Fill in:
   - **URL:** `http://influxdb:8086`
   - **Version:** `2.0`
   - **Token:** `my-super-secret-token`
   - **Organisation:** `tracker`
   - **Bucket:** `telemetry`
6. Click **Update**, then **Done**, then **Deploy** (red button top-right)

### 3b. Test the backend without hardware

Run this command to send a fake telemetry message:

```bash
docker run --rm --network=infra_default eclipse-mosquitto:2 \
  mosquitto_pub -h mosquitto -t tracker/telemetry \
  -m '{"lat":42.360082,"lon":-71.058880,"speed_kmh":0.0,"hdop":1.2,"sats":8,"motion":"STATIONARY","accel_rms_g":0.021,"fft_peak_hz":0.0,"geofence":"INSIDE","alert":false}'
```

Then open InfluxDB at [http://localhost:8086](http://localhost:8086), go to **Data Explorer**, select the `telemetry` bucket and `tracker_telemetry` measurement — you should see the test point.

---

## 4. Flash the ESP32

### 4a. Install PlatformIO

1. Install VS Code: [code.visualstudio.com](https://code.visualstudio.com)
2. Open VS Code → Extensions (Ctrl+Shift+X) → search **PlatformIO IDE** → Install
3. Restart VS Code

### 4b. Edit your WiFi credentials

Open `firmware/esp32/src/wifi_manager.cpp` and change these two lines:

```cpp
static const char *SSID     = "YOUR_SSID";      // ← your WiFi network name
static const char *PASSWORD = "YOUR_PASSWORD";  // ← your WiFi password
```

### 4c. Edit the MQTT broker IP

Open `firmware/esp32/src/mqtt_client.cpp` and change this line:

```cpp
static const char *MQTT_HOST = "192.168.1.100"; // ← your computer's LAN IP
```

To find your computer's IP:
- **Windows:** open Command Prompt → `ipconfig` → look for **IPv4 Address** under your WiFi adapter
- **Mac/Linux:** open Terminal → `ifconfig` or `ip addr`

### 4d. Build and flash

1. Open the `asset-tracker` folder in VS Code (File → Open Folder)
2. Click the PlatformIO alien icon in the left sidebar
3. Under **esp32dev** → click **Build** (tick icon) — wait for `[SUCCESS]`
4. Connect your ESP32 via USB
5. Click **Upload** (right-arrow icon)
6. Click **Monitor** (plug icon) to see serial output

You should see:
```
[WiFi] Connecting........
[WiFi] Connected, IP: 192.168.1.XXX
[MQTT] Connecting... connected
```

---

## 5. Set Up and Flash the STM32

This step requires STM32CubeIDE. The generated HAL files are not in the repo (they are large and machine-specific) — you generate them once with CubeMX.

### 5a. Generate the STM32 project with CubeMX

1. Open STM32CubeIDE → File → New → STM32 Project
2. In the board selector, search **NUCLEO-F446RE** → select it → Next
3. Set Project Name: `asset-tracker-stm32`, location: `firmware/stm32/` inside the repo
4. Click Finish → say **No** to "Initialize all peripherals with default mode"

Now configure each peripheral. Full details are in [`docs/hardware/cubemx-config.md`](hardware/cubemx-config.md) — here is the summary:

| Peripheral | Setting |
|---|---|
| RCC | HSE = Crystal/Ceramic Resonator |
| Clock | HCLK = 180 MHz via PLL |
| USART1 | Async, 9600 baud, DMA RX circular (GPS) |
| USART2 | Async, 115200 baud, TX only (debug, ST-LINK) |
| USART3 | Async, 115200 baud, TX+RX on PB10/PB11 (ESP32) |
| I2C1 | Fast Mode 400 kHz on PB6/PB7 (IMU) |
| FREERTOS | CMSIS_V1, heap = 15360, delete default task |
| SYS Timebase | Change to TIM6 (avoids SysTick conflict) |
| IWDG | Prescaler /32, Reload 4095 (~4s timeout) |

5. Click **Project → Generate Code**

### 5b. Add the firmware source files

The firmware logic lives in:
- `firmware/stm32/Core/Inc/` — all headers
- `firmware/stm32/Core/Src/` — all source files

STM32CubeIDE will have already created `Core/Inc/` and `Core/Src/`. The repo files should merge in automatically since CubeMX generates to the same path.

If CubeIDE doesn't pick up the new subdirectories (`drivers/`, `tasks/`, `classifier/`, `protocol/`), right-click the project in the Project Explorer → Properties → C/C++ Build → Settings → MCU GCC Compiler → Include paths → add:
- `${ProjDirPath}/Core/Inc`
- `${ProjDirPath}/Core/Inc/drivers`
- `${ProjDirPath}/Core/Inc/tasks`
- `${ProjDirPath}/Core/Inc/classifier`
- `${ProjDirPath}/Core/Inc/protocol`

### 5c. Add CMSIS DSP

1. Right-click project → Properties → C/C++ Build → Settings → MCU GCC Compiler → Preprocessor
2. Add: `ARM_MATH_CM4` and `__FPU_PRESENT=1`
3. Go to MCU GCC Linker → Libraries
4. Library paths: add `${ProjDirPath}/Drivers/CMSIS/Lib/GCC`
5. Libraries: add `arm_cortexM4lf_math`

### 5d. Add the main.c USER CODE blocks

Open `Core/Src/main.c` (the CubeMX-generated one). Add the blocks shown in `Core/Src/main.c` reference file inside the matching `USER CODE BEGIN/END` comments.

### 5e. Build and flash

1. Project → Build All — should produce 0 errors
2. Connect the Nucleo via USB (use the USB connector labelled **CN1 — ST-LINK**)
3. Run → Debug (F11) or Run → Run (Ctrl+F11)
4. Open the serial terminal (Window → Show View → Console or use a tool like PuTTY at 115200 baud on the Nucleo's virtual COM port)

---

## 6. Verify End-to-End

Once both boards are flashed and powered:

1. **Place the GPS module near a window** — wait 1-2 minutes for a fix (LED blinks 1/s)
2. **Check ESP32 serial monitor** — you should see:
   ```
   [MQTT] Connecting... connected
   ```
3. **Open Grafana** at [http://localhost:3000](http://localhost:3000)
4. Go to **Dashboards** → **Asset Tracker**
5. You should see the motion stat panel and incoming data points

### Manual test without moving

While stationary at your desk you should see:
- Motion state: **STATIONARY**
- Speed: ~0 km/h
- Geofence: **INSIDE** (default geofence is Boston — if you're not in Boston, update the coords in `state_machine_task.c`)

### Test motion detection

Pick up the tracker and walk around:
- Motion state should change to **WALKING** within ~2 seconds
- Put it in a car: state should change to **DRIVING** when speed exceeds 15 km/h

---

## 7. Run the Host Unit Tests (No Hardware Needed)

These tests verify the UART frame codec and motion classifier decision tree on your PC:

```bash
# Windows (Git Bash or WSL)
cd asset-tracker
cmake -S tests -B tests/build
cmake --build tests/build
ctest --test-dir tests/build --output-on-failure
```

Expected output:
```
Test #1: uart_frame ................  Passed
Test #2: classifier ................  Passed

2/2 tests passed
```

---

## 8. Update the Geofence (Optional)

The default geofence is centred on Boston (42.3601°N, 71.0589°W), radius 200m. To change it, edit `firmware/stm32/Core/Src/tasks/state_machine_task.c`:

```c
float g_geofence_lat      = 42.3601f;   // ← your latitude
float g_geofence_lon      = -71.0589f;  // ← your longitude (negative = West)
float g_geofence_radius_m = 200.0f;     // ← radius in metres
```

Find your coordinates by right-clicking your location in Google Maps.

---

## 9. Stopping and Restarting the Backend

```bash
# Stop all containers (data is preserved)
cd infra && docker compose down

# Start again
cd infra && docker compose up -d

# Wipe all data and start fresh
cd infra && docker compose down -v
```

---

## 10. Troubleshooting

| Symptom | Likely cause | Fix |
|---|---|---|
| GPS LED not blinking | No satellite fix | Move closer to a window; wait 2 min on first use |
| ESP32 serial shows "WiFi Failed" | Wrong SSID/password | Edit `wifi_manager.cpp`, re-flash |
| ESP32 shows "MQTT failed rc=-2" | Wrong broker IP or Docker not running | Check `ipconfig`, update `mqtt_client.cpp`; confirm `docker compose ps` shows containers Up |
| No data in Grafana | Node-RED not configured | Redo step 3a; check Node-RED deploy button was clicked |
| STM32 build error: `arm_math.h not found` | CMSIS DSP not linked | Redo step 5c |
| STM32 build error: `cannot find -larm_cortexM4lf_math` | Library path wrong | Check library search path in step 5c |
| Motion state stuck at UNKNOWN | GPS fix not acquired yet | Wait for GPS fix; speed defaults to 0 which can prevent DRIVING classification |
| Grafana shows "No data" | InfluxDB token mismatch | Check Node-RED influxdb node token matches `my-super-secret-token` |

---

## 11. Project Structure Reference

```
asset-tracker/
├── firmware/
│   ├── stm32/          ← STM32CubeIDE project (open this in CubeIDE)
│   └── esp32/          ← PlatformIO project (open asset-tracker/ in VS Code)
├── infra/
│   └── docker-compose.yml  ← run: docker compose up -d
├── tests/              ← host unit tests (no hardware needed)
├── diagram/            ← interactive block diagram (GitHub Pages)
├── docs/
│   ├── decisions/      ← 6 ADRs explaining design choices
│   └── hardware/       ← CubeMX config reference, wiring
└── README.md
```

---

## 12. Interactive Block Diagram

The live diagram is at: **[https://hersh96.github.io/asset-tracker/](https://hersh96.github.io/asset-tracker/)**

Click any block to see which source files implement it and which ADR explains why it was designed that way.
