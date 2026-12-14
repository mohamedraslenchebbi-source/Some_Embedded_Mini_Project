# Molding System – STM32 Embedded System

## Overview
An STM32-based automated molding system designed to detect and fill designated areas using sensor measurements and coordinated task execution.

## Main Features
- New mold detection through a GPIO input.
- Cavity identification using ADC measurements.
- Automatic filling control using an electrovalve.
- Position tracking along X and Y axes.
- LCD display for filling status and cavity coordinates.
- Real-time task management using FreeRTOS.
- Inter-task synchronization and communication using queues.

## Technologies
- STM32 microcontroller
- Embedded C
- STM32 HAL
- FreeRTOS
- ADC, GPIO and LCD interface

## Software Architecture
The application uses dedicated FreeRTOS tasks for mold detection, cavity identification, filling operations, and status display. Queues coordinate the different stages of the molding process.

## Project Structure
```text
Molding_System/
└── Core/
    └── Src/
        └── main.c
```
