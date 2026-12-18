# ECU FreeRTOS Simulation

**Author:** Muzafar Taghizade  
**Position:** Embedded Software Design Engineer — Technical Assignment  
**Year:** 2026

---

## Overview

FreeRTOS-based ECU simulation for a flight control subsystem.  
Implements 5-layer architecture, 4 RTOS tasks, sensor data management, 10 ms control cycle, and diagnostics.

---

## RTOS & Environment

- **RTOS:** FreeRTOS V10.5.1 (POSIX port)
- **OS:** Linux (Ubuntu/Debian) or WSL
- **Compiler:** GCC (C11)
- **Build:** CMake 4.2.3

---

## Dependencies

```bash
sudo apt update
sudo apt install -y build-essential cmake git
Build
bash
# 1. Clone FreeRTOS-Kernel
git clone https://github.com/FreeRTOS/FreeRTOS-Kernel.git
cd FreeRTOS-Kernel && git checkout V10.5.1 && cd ..

# 2. Clone this repo
git clone https://github.com/Mizi999/ecu-freertos-simulation.git
cd ecu-freertos-simulation

# 3. Copy FreeRTOS-Kernel
cp -r ../FreeRTOS-Kernel ./FreeRTOS-Kernel

# 4. Build
mkdir build && cd build
cmake ..
make
Expected output: [100%] Built target ecu_sim

Run
bash
./ecu_sim <scenario>
Scenario	Command	What happens
valid	./ecu_sim valid	Normal operation: sensor sends valid data, control outputs OUT=value*2+1 for age 10/20/30 ms; DEGRADED after 30 ms
invalid	./ecu_sim invalid	Bad CRC: code=1, count increments; Data Store unchanged
delay	./ecu_sim delay	50 ms timeout: code=2, count increments
stale	./ecu_sim stale	Sensor silent: Control DEGRADED, no repeated diag
recover	./ecu_sim recover	Recovery: val=30.00, code=0, NORMAL
Press Ctrl+C to stop.

Expected Log Example (valid)
text
[SENSOR]  t=200 ms | seq=2 | val=26.00 | VALID
[CONTROL] t=210 ms | val=26.00 | age=10 ms | OUT=53.00
[CONTROL] t=230 ms | val=26.00 | age=30 ms | OUT=53.00
[CONTROL] DEGRADED -> safe output (hold last)
[DIAG]    t=240 ms | code=3 | src=2 | count=1
File Structure
text
src/
├── main.c           → creates 4 tasks, scenario selection
├── data_store.c     → mutex-protected sensor data
├── diag.c           → diagnostic queue
├── control_task.c   → 10 ms control cycle
├── sensor_task.c    → 100 ms sensor simulation
└── watchdog.c       → 5 ms watchdog

inc/
├── data_store.h
├── diag.h
├── control.h
├── sensor_sim.h
└── FreeRTOSConfig.h

docs/                → presentation, technical documents, speech script, logs
CMakeLists.txt
README.md
Diagnostic Codes
Code	Name	Meaning
0	ERR_NONE	No error
1	ERR_INVALID_MSG	CRC/format/ID error
2	ERR_SENSOR_TIMEOUT	50 ms timeout
3	ERR_STALE_DATA	Data older than 30 ms
4	ERR_INCONSISTENT	Inconsistent data
5	ERR_WATCHDOG	Task hang
6	ERR_STARTUP_INTEGRITY	Startup check fail
Documentation
docs/Müzəffər_Tağızadə_Təqdimat.pdf — 13-slide presentation

docs/Müzəffər_Tağızadə_Texniki_Sənəd.pdf — technical document (AZ)

docs/Müzəffər_Tağızadə_Texniki_Sənəd_EN.pdf — technical document (EN)

docs/Müzəffər_Tağızadə_Danışıq_Mətni.pdf — speech script

docs/logs/ — 5 test logs

Known Limitations
POSIX port stack warning (pthread_attr_setstack) — not on real hardware

Ethernet Handler (C) not fully simulated

Fragmented messages, inconsistent data — described in docs, not in code

Control algorithm simplified (value * 2 + 1)

Interfaces simulated (no physical CAN/UART/Ethernet)

Real Hardware Measurements Required
WCET — worst-case execution time per task

Interrupt latency — ISR response time

CAN bus load — delay under heavy traffic

Stack usage — real memory usage
