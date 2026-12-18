# ECU FreeRTOS Simulation

**Author:** Muzafar Taghizade  
**Position:** Embedded Software Design Engineer — Technical Assignment  
**Year:** 2026

---

## Overview

FreeRTOS-based simulation of an **Embedded Control Unit (ECU)** for a flight control subsystem. Implements:
- 5-layer software architecture (Hardware → Driver → Protocol → Shared Services → Application)
- 4 RTOS tasks (Watchdog, Control, Sensor, Diagnostic)
- Sensor data management with source, sequence, and timestamp
- 10 ms control cycle with freshness check (30 ms)
- Diagnostic event management (code, source, time, count)
- 5 test scenarios: `valid`, `invalid`, `delay`, `stale`, `recover`

---

## RTOS

- **FreeRTOS V10.5.1** (POSIX port)
- Justification: lightweight, deterministic, strong ARM Cortex-M support

---

## Environment

- **OS:** Linux (Ubuntu/Debian) or WSL (Windows Subsystem for Linux)
- **Compiler:** GCC 15.2.0 (C11)
- **Build system:** CMake 4.2.3
- **Language:** C

---

## Dependencies

Install required tools:

```bash
sudo apt update
sudo apt install -y build-essential cmake git
Verify installation:

bash
gcc --version
cmake --version
git --version
Build Steps
1. Clone FreeRTOS-Kernel
bash
cd ~
git clone https://github.com/FreeRTOS/FreeRTOS-Kernel.git
cd FreeRTOS-Kernel
git checkout V10.5.1
cd ..
2. Clone this repository
bash
git clone https://github.com/Mizi999/ecu-freertos-simulation.git
cd ecu-freertos-simulation
3. Copy FreeRTOS-Kernel into project root
bash
cp -r ~/FreeRTOS-Kernel ./FreeRTOS-Kernel
(Alternatively, clone FreeRTOS-Kernel directly inside the project root: git clone https://github.com/FreeRTOS/FreeRTOS-Kernel.git)

4. Build
bash
mkdir build
cd build
cmake ..
make
Expected output:

text
[100%] Built target ecu_sim
5. Run
bash
./ecu_sim valid
./ecu_sim invalid
./ecu_sim delay
./ecu_sim stale
./ecu_sim recover
Press Ctrl+C to stop.

Simulation Scenarios — How to Run
The application supports 5 scenarios, selected via command-line argument:

bash
./ecu_sim <scenario>
If no argument is given, the default scenario is valid.

1. valid — Normal Operation
Command:

bash
./ecu_sim valid
What happens:

Sensor sends valid data every 100 ms (val = 25..29)

Control reads data every 10 ms, computes OUT = value * 2 + 1

Data is fresh for 30 ms → OUT is produced

After 30 ms without new data → DEGRADED (safe output hold)

New sensor data arrives → NORMAL again

Expected log:

text
[MAIN] Scenario: VALID (default)
[SENSOR]  t=100 ms | seq=1 | val=28.00 | VALID
[CONTROL] t=110 ms | val=28.00 | age=10 ms | OUT=57.00
[CONTROL] t=120 ms | val=28.00 | age=20 ms | OUT=57.00
[CONTROL] t=130 ms | val=28.00 | age=30 ms | OUT=57.00
[CONTROL] DEGRADED -> safe output (hold last)
[DIAG]    t=140 ms | code=3 | src=2 | count=1
Expected behavior:

age=10, 20, 30 → OUT=57.00 (normal)

age>30 → DEGRADED

code=3 (ERR_STALE_DATA), src=2 (SRC_B_CAN)

2. invalid — Bad CRC / Invalid Message
Command:

bash
./ecu_sim invalid
What happens:

Sensor sends invalid data every 100 ms (INVALID CRC)

Data is not written to Data Store (last valid value preserved)

Diagnostic event is generated: code=1 (ERR_INVALID_MSG)

count increments with each repeated error

Expected log:

text
[MAIN] Scenario: INVALID_CRC
[SENSOR] t=100 ms | seq=1 | INVALID CRC
[DIAG]   t=100 ms | code=1 | src=2 | count=1
[SENSOR] t=200 ms | seq=2 | INVALID CRC
[DIAG]   t=200 ms | code=1 | src=2 | count=2
Expected behavior:

code=1 (ERR_INVALID_MSG)

count increments (1, 2, 3, ...)

No [CONTROL] output (Data Store is empty)

3. delay — 50 ms Timeout
Command:

bash
./ecu_sim delay
What happens:

Sensor request is sent, but response is delayed by 50 ms

Timeout event is generated: code=2 (ERR_SENSOR_TIMEOUT)

count increments with each repeated timeout

Expected log:

text
[MAIN] Scenario: DELAY
[SENSOR] t=100 ms | seq=1 | REQUEST sent, waiting...
[SENSOR] t=150 ms | seq=1 | TIMEOUT (50 ms)
[DIAG]   t=150 ms | code=2 | src=2 | count=1
Expected behavior:

code=2 (ERR_SENSOR_TIMEOUT)

count increments (1, 2, 3, ...)

No [CONTROL] output

4. stale — Sensor Silent (Data Loss)
Command:

bash
./ecu_sim stale
What happens:

Sensor is silent (no data written)

Control enters DEGRADED after 30 ms

No repeated diagnostic messages (state change once)

Expected log:

text
[MAIN] Scenario: STALE
[SENSOR] t=100 ms | seq=1 | STALE (no update)
[SENSOR] t=200 ms | seq=2 | STALE (no update)
...
Expected behavior:

No [DIAG] after first state change

Control stays in DEGRADED

code=3 (ERR_STALE_DATA) only once (at startup)

5. recover — Recovery
Command:

bash
./ecu_sim recover
What happens:

Sensor sends valid data (val=30.00) every 100 ms

Control returns to NORMAL

OUT=61.00 (30 * 2 + 1)

Diagnostic event: code=0 (ERR_NONE)

Expected log:

text
[MAIN] Scenario: RECOVER
[SENSOR]  t=100 ms | seq=1 | val=30.00 | RECOVER
[CONTROL] NORMAL -> recovered
[CONTROL] t=110 ms | val=30.00 | age=10 ms | OUT=61.00
[DIAG]    t=110 ms | code=0 | src=2 | count=1
Expected behavior:

code=0 (ERR_NONE)

OUT=61.00

NORMAL state

File Structure
text
ecu-freertos-simulation/
├── src/
│   ├── main.c           → creates 4 tasks, startup check, scenario selection
│   ├── data_store.c     → mutex-protected sensor data store
│   ├── diag.c           → diagnostic queue and reporter task
│   ├── control_task.c   → 10 ms control cycle, freshness check
│   ├── sensor_task.c    → 100 ms sensor simulation (5 scenarios)
│   └── watchdog.c       → 5 ms watchdog monitor
├── inc/
│   ├── data_store.h     → sensor_data_t struct, API
│   ├── diag.h           → diag_code_t, diag_source_t, diag_event_t
│   ├── control.h        → control_compute(), control_task()
│   ├── sensor_sim.h     → sim_scenario_t, sensor_sim_task()
│   └── FreeRTOSConfig.h → FreeRTOS configuration
├── docs/
│   ├── Müzəffər_Tağızadə_Təqdimat.pdf
│   ├── Müzəffər_Tağızadə_Texniki_Sənəd.pdf
│   ├── Müzəffər_Tağızadə_Texniki_Sənəd_EN.pdf
│   ├── Müzəffər_Tağızadə_Danışıq_Mətni.pdf
│   └── logs/
│       ├── valid.txt
│       ├── invalid.txt
│       ├── delay.txt
│       ├── stale.txt
│       └── recover.txt
├── CMakeLists.txt
├── README.md
└── .gitignore
Test Results
Scenario	Result
VALID	OUT=53.00 (age 10/20/30 ms)
INVALID_CRC	code=1, count increments
DELAY	code=2, 50 ms timeout
STALE	DEGRADED, no repeat
RECOVER	code=0, val=30.00
Sample log (VALID):

text
[SENSOR]  t=200 ms | seq=2 | val=26.00 | VALID
[CONTROL] t=210 ms | val=26.00 | age=10 ms | OUT=53.00
[CONTROL] t=230 ms | val=26.00 | age=30 ms | OUT=53.00
[CONTROL] DEGRADED -> safe output (hold last)
[DIAG]    t=240 ms | code=3 | src=2 | count=1
Diagnostic Codes Reference
Code	Name	Meaning
0	ERR_NONE	No error (recovery)
1	ERR_INVALID_MSG	CRC/format/ID error
2	ERR_SENSOR_TIMEOUT	50 ms timeout
3	ERR_STALE_DATA	Data older than 30 ms
4	ERR_INCONSISTENT	Inconsistent data
5	ERR_WATCHDOG	Task hang
6	ERR_STARTUP_INTEGRITY	Startup check fail
Source Codes Reference
Code	Name	Interface
1	SRC_A_UART	A (UART)
2	SRC_B_CAN	B (CAN)
3	SRC_C_ETH	C (Ethernet)
4	SRC_D_DIAG	D (Diagnostics)
5	SRC_SYSTEM	System
Documentation
docs/Müzəffər_Tağızadə_Təqdimat.pdf — 13-slide presentation

docs/Müzəffər_Tağızadə_Texniki_Sənəd.pdf — technical document (AZ)

docs/Müzəffər_Tağızadə_Texniki_Sənəd_EN.pdf — technical document (EN)

docs/Müzəffər_Tağızadə_Danışıq_Mətni.pdf — speech script

docs/logs/ — test logs (5 scenarios)

Known Limitations
POSIX port stack warning (pthread_attr_setstack) — not present on real hardware

Ethernet Handler (C) not fully simulated

Fragmented messages and inconsistent data described in documentation, not in code

Control algorithm simplified (value * 2 + 1)

Interfaces simulated (no physical CAN/UART/Ethernet)

Real Hardware Considerations
To verify on real hardware, the following measurements are required:

WCET — worst-case execution time per task

Interrupt latency — ISR response time

CAN bus load — delay under heavy traffic

Stack usage — real memory usage

License
