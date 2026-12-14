# ATM Management System – FreeRTOS

## Overview
An embedded ATM management system developed in C using FreeRTOS and STM32 peripherals. The application organizes the main banking operations through independent real-time tasks.

## Main Features
- Bank card detection and authentication.
- Card information retrieval and validation.
- PIN code verification with a limited number of attempts.
- Account information retrieval.
- Balance consultation and cash withdrawal.
- Account statement printing.
- Transaction cancellation.
- Timeout management and automatic card rejection.
- Semaphore, mutex and queue-based synchronization.

## FreeRTOS Architecture
The application is organized into five main tasks:
- `tDefault`: Displays the card insertion prompt.
- `tAuthentification`: Reads and validates card information.
- `tPinVerif`: Handles PIN verification.
- `tService`: Processes the selected banking operation.
- `timerTask`: Handles timeout events.

## Hardware and Technologies
- STM32F4 Discovery
- C programming language
- FreeRTOS
- Tasks, queues, semaphores and mutexes
- Interrupt synchronization
- Embedded banking-system simulation

## Source Code
The main application is available in `main.c`.
