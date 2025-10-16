# Bike Shifter ANT Transmitter

A wireless bike shifter transmitter that sends gear shift commands via ANT encrypted transmission.

## Overview

This project implements a bike shifter transmitter using an nRF52-series microcontroller with ANT wireless communication. The device allows cyclists to wirelessly control electronic derailleurs or bike computers by pressing buttons to shift gears up or down.

## Features

- **Wireless Gear Shifting**: Send gear shift commands via ANT encrypted broadcast transmission
- **Dual Button Control**: 
  - Button0: Gear shift up (shiftgear++)
  - Button1: Gear shift down (shiftgear--)
- **Visual Feedback**: LEDs indicate button presses
- **Encrypted Communication**: Secure ANT transmission with encryption
- **Real-time Logging**: Comprehensive debug logging via UART

## Hardware Requirements

- nRF52 series development board (nRF52832, nRF52840, etc.)
- Two push buttons (SW0, SW1)
- Two LEDs (LED0, LED1)
- ANT-compatible antenna

## Software Requirements

- Zephyr RTOS
- nRF Connect SDK
- ANT stack with encryption support

## Button Mapping

| Button | Function | ANT Command | LED |
|--------|----------|-------------|-----|
| Button0 (SW0) | Shift Up | `0x01` | LED0 |
| Button1 (SW1) | Shift Down | `0x02` | LED1 |

## ANT Protocol Details

### Channel Configuration
- **Channel Type**: Master (Transmitter)
- **Encryption**: Basic Request Mode
- **Network**: Default (0x00)
- **Device Type**: Configurable via Kconfig
- **Transmission Type**: Configurable via Kconfig
- **Channel Period**: Configurable via Kconfig

### Message Format
The ANT encrypted broadcast message contains:
- **Byte 0-6**: Reserved (currently unused)
- **Byte 7**: Gear shift command
  - `0x00`: No command
  - `0x01`: Shift up
  - `0x02`: Shift down

**Note**: The gear shift command is sent in the last byte of the broadcast message. The ANT stack handles encryption automatically using the configured encryption key and device ID.

### Encryption
- **Key**: `{0x03, 0x01, 0x04, 0x01, 0x05, 0x09, 0x02, 0x06, 0x05, 0x03, 0x05, 0x08, 0x09, 0x07, 0x09, 0x03}`
- **Device ID**: `{0x01, 0x23, 0x45, 0x67}`
- **Mode**: Basic Request Mode
- **Decimation Rate**: 1

## Configuration

### Project Configuration (`prj.conf`)
```conf
CONFIG_ANT=y
CONFIG_ANT_ENCRYPTED_CHANNELS=15
CONFIG_ANT_EVALUATION_KEY=y
CONFIG_NCS_SAMPLES_DEFAULTS=y
CONFIG_LOG=y
CONFIG_LOG_MODE_DEFERRED=y
CONFIG_ANT_ENCRYPTION_NUM_CHANNELS=1
CONFIG_HEAP_MEM_POOL_SIZE=4096
CONFIG_RESET_ON_FATAL_ERROR=n
```

### Customizable Parameters
- `CONFIG_RF_FREQ`: RF frequency
- `CONFIG_ID_TRANS_TYPE`: Transmission type
- `CONFIG_ID_DEV_TYPE`: Device type
- `CONFIG_CHAN_PERIOD`: Channel period


## How It Works

The bike shifter uses ANT encrypted broadcast transmission with the following flow:

1. **Button Press**: User presses Button0 (shift up) or Button1 (shift down)
2. **Command Setting**: `ant_set_gear_shift_command()` sets the gear shift command
3. **Broadcast Transmission**: The ANT stack continuously broadcasts data
4. **Command Injection**: When `EVENT_TX` occurs, the gear shift command is injected into the broadcast data
5. **Encryption**: The ANT stack automatically encrypts the broadcast data
6. **Transmission**: The encrypted broadcast is transmitted over the air
7. **Command Reset**: The gear shift command is cleared after transmission (one-shot)

### Transmission Timing
- Commands are sent in the next available broadcast slot
- The ANT stack handles timing and encryption automatically
- Commands are one-shot (cleared after transmission)

