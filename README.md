# Biped Sequence Motion Controller

A servo control system for biped robotics using Arduino and Robokits servo controller board.

## Table of Contents

- [Overview](#overview)
- [Hardware Requirements](#hardware-requirements)
- [Setup Instructions](#setup-instructions)
- [Programming Guide](#programming-guide)
- [API Reference](#api-reference)
- [Troubleshooting](#troubleshooting)
- [Important Warnings](#important-warnings)

## Overview

This project provides motion control for biped robots using a dual-MCU Arduino-based servo controller. The system operates autonomously once programmed, executing predefined servo sequences for robot locomotion.

### Key Features

- USB programming only (no serial/bluetooth dependency)
- Autonomous operation after programming
- Support for up to 18 servos
- Simple sequence-based programming model
- Factory-programmed servo driver (no modification needed)

## Hardware Requirements

- Robokits servo controller board (dual-MCU)
- Arduino-compatible master MCU
- USB cable for programming
- Servo motors (up to 18)
- Power supply for servos

## Setup Instructions

### 1. Jumper Configuration

**CRITICAL**: Set the board jumper to **USER MODE**

> **Warning**: If jumper is in PC MODE, your code will not execute

### 2. Programming Method

- **Supported**: USB programming only
- **Not supported**: Serial Monitor, Bluetooth control, PC-controlled mode

## Programming Guide

### Code Structure Overview

The firmware uses a dual-MCU architecture:

- **Master Arduino**: Runs your custom code
- **Servo Driver MCU**: Factory programmed (do not modify)

### Editing Guidelines

#### SAFE TO EDIT

```cpp
void UserCode(void) {
    // Add your servo sequences here
    //------------------------------Code Flow------------------------------
    ServoSetAll(1500,1500,2000,2000,1500,0,0,0,0,0,0,0,0,0,0,0,0,0);
    delay(300);

    ServoSetAll(1500,1500,1500,1500,1500,0,0,0,0,0,0,0,0,0,0,0,0,0);
    delay(300);
}
```

#### DO NOT MODIFY

- `setup()`
- `loop()`
- `PCControlledCode()`
- Any `I2C_...` functions
- Serial-related code
- Wire/I2C configuration

## API Reference

### ServoSetAll() Function

Controls all servo positions simultaneously.

**Syntax:**

```cpp
ServoSetAll(S1, S2, S3, S4, S5, S6, S7, S8, S9, S10, S11, S12, S13, S14, S15, S16, S17, S18);
```

**Parameters:**

- **S1-S18**: Servo pulse widths (500-2500) or 0 to ignore
- **1500**: Center position
- **500**: Minimum position
- **2500**: Maximum position
- **0**: Servo ignored (no movement)

**Example:**

```cpp
// Move only servos 1 and 2 to center position
ServoSetAll(1500,1500,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0);
```

### Timing Control

Use `delay()` to control motion speed:

```cpp
delay(300);  // Wait 300ms between movements
```

- **Increase delay**: Slower movement
- **Decrease delay**: Faster movement
- **Never remove delays**: Can cause synchronization issues

## Troubleshooting

| Issue                | Solution                                    |
| -------------------- | ------------------------------------------- |
| Code doesn't execute | Check jumper is set to USER MODE            |
| No servo movement    | Verify power supply and servo connections   |
| Erratic behavior     | Ensure delays are present between movements |
| Upload fails         | Use USB programming only, not serial        |

## Important Warnings

### Communication Limitations

- **Serial Monitor**: Will not work (expected behavior)
- **Bluetooth**: Will not work (expected behavior)
- **PC Control**: Disabled due to compatibility issues

### Firmware Protection

- **Master MCU**: User programmable
- **Servo Driver MCU**: Factory programmed - **DO NOT MODIFY**

### Programming Best Practices

1. Only edit the `UserCode()` function
2. Always include delays between servo movements
3. Test with small movements first
4. Use center position (1500) as safe starting point

## Example Code

```cpp
void UserCode(void) {
    // Walking sequence example

    // Step 1: Lift right leg
    ServoSetAll(1500,1500,2000,1000,1500,0,0,0,0,0,0,0,0,0,0,0,0,0);
    delay(500);

    // Step 2: Move forward
    ServoSetAll(1700,1300,2000,1000,1500,0,0,0,0,0,0,0,0,0,0,0,0,0);
    delay(500);

    // Step 3: Place right leg
    ServoSetAll(1700,1300,1500,1500,1500,0,0,0,0,0,0,0,0,0,0,0,0,0);
    delay(500);

    // Return to center
    ServoSetAll(1500,1500,1500,1500,1500,0,0,0,0,0,0,0,0,0,0,0,0,0);
    delay(500);
}
```
