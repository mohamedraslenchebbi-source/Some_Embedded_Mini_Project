# Smart Cane – Assistive Embedded System

## Overview
An STM32-based smart cane designed to assist visually impaired people by detecting nearby obstacles and providing vibration feedback. The system also includes an emergency alert mechanism.

## Main Features
- Ultrasonic distance measurement.
- Obstacle detection and distance monitoring.
- Vibration feedback to indicate nearby obstacles.
- Separate vibration outputs for different detection zones.
- Emergency button with SMS alert transmission.
- UART communication for emergency notifications.
- FreeRTOS-based multitasking and inter-task queues.

## Hardware and Technologies
- STM32 microcontroller
- Ultrasonic sensor
- Vibration motors
- Emergency push button
- UART communication module
- STM32 HAL
- FreeRTOS
- GPIO, timers and UART peripherals

## Source Code
The main application is available in `Core/Src/main.c`.
