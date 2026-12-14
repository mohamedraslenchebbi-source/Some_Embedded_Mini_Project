# Automatic Drill Press – STM32 Embedded System

## Overview
An STM32-based embedded system simulating the operation of an automatic drill press. The system manages motor activation, upward and downward movement, position monitoring, and emergency stop handling.

## Main Features
- Motor control for automatic drilling operations.
- Upward and downward movement commands.
- Upper and lower position sensor monitoring.
- Emergency stop management.
- Fault indication using status LEDs.
- Fault recovery and restart management.
- Real-time task execution using FreeRTOS.
- Generic task implementation for movement control.

## Technologies
- STM32 microcontroller
- Embedded C
- STM32 HAL
- FreeRTOS
- GPIO
- Digital sensors and push buttons

## Software Architecture
The application uses independent FreeRTOS tasks to manage emergency stop operations and motor movement commands. GPIO inputs monitor operator commands and position sensors, while GPIO outputs control the motor and status indicators.

## Project Structure
```text
Automatic_Drill_Press/
└── Core/
    └── Src/
        └── main.c
