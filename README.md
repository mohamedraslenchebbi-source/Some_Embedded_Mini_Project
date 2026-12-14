# Embedded Systems & FreeRTOS Projects

A collection of embedded systems and microcontroller-based projects developed using **STM32**, **C programming**, **STM32 HAL**, and **FreeRTOS**.

This repository showcases practical applications involving real-time task management, sensor interfacing, automation, motor control, and embedded system design.

## Projects

### 1. Metal Detector
An embedded metal detection system featuring obstacle detection, battery voltage monitoring, and motor control.

**Key features:**
- Metal and obstacle detection.
- Battery voltage monitoring using ADC.
- Motor control and alert management.
- FreeRTOS tasks and queues for concurrent operations.

### 2. Weather Station
An embedded weather monitoring system designed to acquire and process environmental measurements.

**Key features:**
- Temperature, pressure, humidity, and light acquisition.
- Sensor communication through SPI, I2C, ADC, and timers.
- Bluetooth data transmission.
- FreeRTOS tasks, queues, and mutex synchronization.

### 3. Molding System
An automated molding system integrating position control, cavity detection, and filling operations.

**Key features:**
- Mold and cavity detection.
- X/Y positioning control.
- Automatic filling through an electrovalve.
- LCD-based status display.
- FreeRTOS task coordination.

### 4. Automatic Drill Press
An embedded control system for an automatic drilling machine.

**Key features:**
- Motor and drilling movement control.
- Upward and downward movement management.
- Emergency stop handling.
- Sensor-based operation and fault indication.
- FreeRTOS-based task management.

### 5. Smart Cane for Visually Impaired People
An assistive embedded system designed to improve obstacle awareness and provide emergency notification.

**Key features:**
- Ultrasonic obstacle detection.
- Vibration-based feedback.
- Emergency button.
- SMS alert transmission through UART.
- FreeRTOS tasks and synchronization mechanisms.

### 6. ATM Management System
A simulated automated teller machine application implemented using STM32 and FreeRTOS.

**Key features:**
- Bank card detection and authentication.
- PIN verification with limited attempts.
- Account and balance management.
- Withdrawal and transaction services.
- Timeout and card rejection management.
- FreeRTOS tasks, queues, semaphores, and mutexes.

## Technologies & Tools

- **Programming:** C
- **Microcontrollers:** STM32
- **Framework:** STM32 HAL
- **Real-Time Operating System:** FreeRTOS
- **Communication Protocols:** UART, SPI, I2C
- **Peripherals:** ADC, GPIO, Timers
- **Concepts:** Embedded Systems, Real-Time Scheduling, Interrupt Handling, Task Synchronization, Sensor Interfacing, and Automation.

## Repository Structure

```text
Some_Embedded_Mini_Project/
├── Metal_Detector/
├── Weather_Station/
├── Molding_System/
├── Automatic_Drill_Press/
├── Smart_Cane/
├── ATM_FreeRTOS/
└── README.md
```

## Purpose

This repository documents practical embedded systems projects and demonstrates the application of microcontroller programming, real-time operating systems, hardware interfacing, and automation concepts.
