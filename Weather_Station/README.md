# Weather Station – STM32 Embedded System

## Overview
An STM32-based embedded weather monitoring system designed to acquire and process environmental measurements, including temperature, atmospheric pressure, ambient light, and humidity.

## Main Features
- Temperature and atmospheric pressure acquisition using an MS5534A sensor.
- Ambient light measurement through ADC.
- Humidity measurement using I2C and timer input capture.
- Bluetooth communication for transmitting measurements.
- Data processing using dedicated FreeRTOS tasks.
- Inter-task communication using FreeRTOS queues.
- UART resource protection using a mutex.

## Technologies
- STM32 microcontroller
- Embedded C
- STM32 HAL
- FreeRTOS
- ADC, SPI, I2C, UART and Timer peripherals
- MS5534A pressure and temperature sensor

## Software Architecture
The application is divided into dedicated FreeRTOS tasks for temperature and pressure acquisition, light measurement, humidity acquisition, Bluetooth communication, and data processing.

## Project Structure
```text
Weather_Station/
└── Core/
    └── Src/
        └── main.c
```
