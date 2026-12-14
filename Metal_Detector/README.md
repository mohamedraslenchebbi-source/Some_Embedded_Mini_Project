# Metal Detector – STM32 Embedded System

## Overview
We propose to design and develop an STM32-based embedded system designed to detect metallic objects while managing obstacle detection, motor control, and battery monitoring. This robot is designed to detect metallic objects, offering a potential solution for replacing soldiers in mine-detection operations, as well as for searching for valuable items such as jewelry.
![Uploading image.png…]()


The proposed robot provides the following functionalities:
- Mobility System: It is equipped with two tracks (left and right), each driven by a DC motor and powered by batteries.
- Metal Detection: It incorporates a metal detector sensor that activates a buzzer whenever a metallic object is detected.
- Obstacle Detection and Avoidance: It includes a distance sensor that enables the robot to detect and avoid obstacles in its path.
- Battery Management: It is equipped with a voltage sensor to monitor and measure the battery level.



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
