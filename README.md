# STM32F030C8T6 – Embedded Systems Projects

A collection of practical embedded C exercises and projects developed using the **STM32F030C8T6 ARM Cortex-M0 microcontroller**.

The projects focus on low-level peripheral configuration, direct register manipulation, GPIO control, timers, interrupts, ADC operation and hardware interfacing.

## Projects

| # | Project | Description |
|---|---|---|
| 1 | LED Blinking | GPIO configuration and LED control using software delays. |
| 2 | Button-Controlled LED | Reading digital inputs and controlling an LED using a push button with an internal pull-up resistor. |
| 3 | AND Logic Gate | Implementing a two-input AND logic function using push buttons and an LED. |
| 4 | XOR Logic Gate | Implementing a two-input XOR logic function using GPIO inputs and an LED output. |
| 5 | LED Chaser | Sequential LED control using push-button input and GPIO manipulation. |
| 6 | Timer Interrupt LED | Periodic LED blinking using TIM3 update interrupts and NVIC configuration. |
| 7 | Clock Output (MCO) | Configuring the Microcontroller Clock Output to expose SYSCLK on a GPIO pin (can be measured with an oscilloscope or logic analyzer). |
| 8 | Four-Digit Seven-Segment Display | Multiplexing a four-digit common-cathode display using GPIO and timer interrupts. |
| 9 | Timer-Based Execution Time Measurement | Measuring the execution time of repeated arithmetic operations using TIM6 and displaying the result on a seven-segment display. |
| 10 | ADC and Potentiometer | Reading an analog voltage using ADC1 and displaying the digital conversion result on a seven-segment display. |

## Technical Skills

- Embedded C programming.
- ARM Cortex-M0 microcontroller programming.
- Direct register-level programming.
- GPIO configuration and manipulation.
- Digital input and output handling.
- Timer and counter configuration.
- Interrupt handling and NVIC configuration.
- Analog-to-Digital Conversion (ADC).
- Seven-segment display multiplexing.
- Clock configuration and MCO output.
- Basic execution-time measurement.

## Development Environment

- **Microcontroller:** STM32F030C8T6
- **Architecture:** ARM Cortex-M0
- **Programming Language:** C
- **CMSIS:** STM32F0 device headers
- **Peripheral Access:** Direct register manipulation

## Repository Structure

```text
STM32F030C8T6-Projects/
│
├── README.md
│
├── 01-LED-Blink/
├── 02-Button-Controlled-LED/
├── 03-AND-Gate/
├── 04-XOR-Gate/
├── 05-LED-Chaser/
├── 06-Timer-Interrupt/
├── 07-Clock-Output-MCO/
├── 08-Seven-Segment-Display/
├── 09-Execution-Time-Measurement/
└── 10-ADC-Potentiometer/
```

## Purpose

This repository documents my practical development work with STM32 microcontrollers, with an emphasis on understanding peripheral operation, hardware configuration and low-level embedded firmware development.

Additional projects and improvements will be added over time.
