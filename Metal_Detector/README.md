# Metal Detector – STM32 Embedded System

## Overview
An STM32-based embedded system designed to detect metallic objects while managing obstacle detection, motor control, and battery monitoring.

## Main Features
- Metal detection using a digital input.
- Obstacle detection using ADC measurements.
- Battery voltage monitoring.
- Motor control through GPIO outputs.
- Real-time task management using FreeRTOS.
- Inter-task communication using FreeRTOS queues.

## Technologies
- STM32 microcontroller
- Embedded C
- STM32 HAL
- FreeRTOS
- ADC and GPIO peripherals

## Software Architecture
The application is organized into independent FreeRTOS tasks responsible for motorization, obstacle detection, battery monitoring, and metal detection. Queues are used to exchange information between tasks.

## Project Structure
```text
Metal_Detector/
└── Core/
    └── Src/
        └── main.c

```
