# Real-Time Industrial Controller

## 1. Project Overview

This project aims to develop a modular embedded firmware application for an industrial controller using Embedded C.

The initial implementation uses a host-based simulation environment to develop and test the controller's application logic before adapting it to an STM32F407 microcontroller.

The project focuses on sensor monitoring, fault detection, controller state management, diagnostic reporting and fault recovery.

## 2. Development Environment

- Programming Language: C
- Compiler: GCC 11.2.0
- IDE: Visual Studio Code
- Operating System: Windows 11
- Version Control: Git and GitHub
- Target Microcontroller: STM32F407 (planned platform adaptation)
- Current Development Environment: Host-based software simulation

## 3. Implemented Features

 1.Sensor Monitoring and Management

- Defined sensor status using an enumeration (`enum`).
- Created a sensor data structure using `struct`.
- Implemented temperature classification.
- Developed a sensor manager to process multiple sensor readings.
- Tested normal, warning, critical and invalid temperature conditions.
- Verified boundary conditions.

**Temperature Classification**

| Temperature               | Status |

| Below -40°C               | INVALID |
| -40°C to below 60°C       | NORMAL |
| 60°C to below 80°C        | WARNING |
| 80°C to 125°C             | CRITICAL |
| Above 125°C               | INVALID |

*These are simulated project requirements, not universal industrial temperature limits.*

 2.Fault Detection and Identification

- Implemented controller states using an enumeration.
- Developed a fault management module.
- Configured the controller to enter a fault state when any sensor reports CRITICAL or INVALID.
- Implemented early-return logic for fault detection.
- Used pointer parameters to communicate the faulty sensor ID from the fault manager to the main application.
- Implemented fault reporting and simulated safe-shutdown requests.

**Fault Management Policy**

| Sensor condition              | Controller response |

| NORMAL                        | Continue operation |
| WARNING                       | Continue operation |
| CRITICAL                      | Enter fault state |
| INVALID                       | Enter fault state |

3.Fault-State Management and Recovery
1. Latched fault behavior.
2. Explicit recovery request.
3. Recovery validation against all sensor statuses.
4. Multi-cycle simulation.
5. Successful and failed recovery tests.



4. Finite State Machine

Implemented a finite state machine (FSM) to manage
industrial controller state transitions.

### Controller States
- CONTROLLER_RUNNING
- CONTROLLER_FAULT

### Controller Events
- EVENT_NONE
- EVENT_FAULT_DETECTED
- EVENT_RECOVERY_REQUESTED

### State Transition Rules
- RUNNING + FAULT_DETECTED → FAULT
- FAULT + NONE → FAULT
- FAULT + RECOVERY_REQUESTED → RUNNING,
  only after successful sensor validation.

### Testing
- Verified fault detection.
- Verified latched fault behaviour.
- Verified successful recovery.
- Verified rejection of recovery when a
  critical sensor remains active.

### Day 5 – Diagnostic Logging and Python Log Analysis

**Implemented in C:**
- Created a structured `LogEntry` using a C structure.
- Implemented file-based diagnostic logging.
- Recorded fault detection, accepted recovery, and rejected recovery events.
- Stored diagnostic events in `controller.log`.

**Implemented in Python:**
- Created `read_log.py` to read controller logs.
- Implemented line-by-line file processing.
- Added event filtering for fault detection and recovery outcomes.

**Validation:**
- Verified successful fault detection logging.
- Verified recovery rejection when a sensor remains critical.
- Verified recovery acceptance when all sensors return to healthy states.

**Learning outcome:** Integrated a C-based simulated controller with a Python diagnostic log analyser.

## 4. Project Structure

```text
industrial-controller/
│
├── application/
│   ├── sensor_monitor.h
│   ├── sensor_monitor.c
│   ├── sensor_manager.h
│   ├── sensor_manager.c
│   ├── fault_manager.h
│   └── fault_manager.c
│
├── main.c
├── .gitignore
└── README.md
```

## 5. Build and Run

Compile the project from the repository root:

```bash
gcc main.c application/sensor_monitor.c application/sensor_manager.c application/fault_manager.c -I application -o controller
```

Run the executable in PowerShell:

```powershell
.\controller.exe
```

## 6. Testing Performed

The following scenarios have been tested:

| Test scenario | Expected result | Status |

| All sensors NORMAL | Controller RUNNING | PASS |
| One sensor WARNING | Controller RUNNING | PASS |
| One sensor CRITICAL | Controller FAULT | PASS |
| One sensor INVALID | Controller FAULT | PASS |
| Multiple critical sensors | Controller FAULT | PASS |
| Faulty sensor identification | Correct sensor ID reported | PASS |

## 7. Current Limitations

- The application currently runs as a host-based software simulation.
- Sensor readings are manually supplied test values.
- Safe shutdown is a simulated software request, not a physical hardware shutdown.
- Hardware peripheral communication has not yet been implemented or validated.

## 8. Planned Development

- Controller state machine and fault recovery.
- Diagnostic event logging.
- Watchdog monitoring.
- UART command interface simulation.
- SPI and I2C sensor interface simulation.
- Firmware update and validation simulation.
- Bootloader and rollback workflow simulation.
- STM32F407 register-level and HAL platform adaptation.
- Automated testing and code-quality improvements.

## 9. Repository

GitHub: https://github.com/Anisha778/industrial-controller