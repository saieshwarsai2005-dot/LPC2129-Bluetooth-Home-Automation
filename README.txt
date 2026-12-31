# Smartphone-Based Home Automation Using LPC2129 (ARM7) & Bluetooth

An Embedded C home automation system built on the **NXP LPC2129 (ARM7TDMI-S)** microcontroller (RhydoLABZ development board) and an **HC-05 Bluetooth module**. It supports both **wireless smartphone control** via UART0 and **local manual push-button control**.

## Features
- **Dual Operating Modes:**
  - **Bluetooth Mode (Default at startup):** Control appliances wirelessly from a smartphone Serial Bluetooth Terminal app (`9600 bps`).
  - **Manual Mode:** Toggle appliances locally using onboard tactile switches (`SW1`, `SW2`).
- **Real-Time Status Feedback:** Sends confirmation messages (`BULB ON`, `BULB OFF`, `FAN ON`, `FAN OFF`, `MANUAL MODE`, `BLUETOOTH MODE`) back to the smartphone over UART0.
- **Mode Indicator LED:** Dedicated status LED (`P0.19`) indicates whether the system is in Manual Mode (`ON`) or Bluetooth Mode (`OFF`).
- **AC Load Ready:** Directly drives onboard active-low LEDs for low-voltage testing or interfaces with **MOC3021 + BT136 TRIAC driver circuits** for 230V AC appliances.

## Hardware & Pin Mapping

| Component | LPC2129 Pin | Direction | Function |
| :--- | :--- | :--- | :--- |
| **HC-05 `TXD`** | `P0.1` (`RXD0`) | Input | Receives serial commands from smartphone |
| **HC-05 `RXD`** | `P0.0` (`TXD0`) | Output | Sends status feedback to smartphone |
| **SW1** | `P0.14` | Input (Active-Low) | Manual Fan ON/OFF toggle |
| **SW2** | `P0.15` | Input (Active-Low) | Manual Bulb ON/OFF toggle |
| **SW3** | `P0.16` | Input (Active-Low) | Mode Select (Bluetooth ↔ Manual) |
| **Bulb / TRIAC 1** | `P0.17` | Output (Active-Low) | Controls Bulb LED / TRIAC driver |
| **Fan / TRIAC 2** | `P0.18` | Output (Active-Low) | Controls Fan LED / TRIAC driver |
| **Mode Status LED** | `P0.19` | Output (Active-Low) | `ON` = Manual Mode, `OFF` = Bluetooth Mode |

## Smartphone Command Protocol (9600 Baud)

| Command | Action | Phone Response |
| :---: | :--- | :--- |
| `a` | Turn Bulb **ON** | `BULB ON` |
| `b` | Turn Bulb **OFF** | `BULB OFF` |
| `c` | Turn Fan **ON** | `FAN ON` |
| `d` | Turn Fan **OFF** | `FAN OFF` |
| `e` | Turn Bulb & Fan **ON** | `BULB ON,FAN ON` |
| `f` | Turn Bulb & Fan **OFF** | `BULB OFF,FAN OFF` |

## Software & Tools Used
- **Microcontroller:** NXP LPC2129 (12 MHz Crystal, 60 MHz CCLK)
- **IDE & Compiler:** Keil uVision 4 (Embedded C)
- **Flashing Tool:** Flash Magic (ISP via UART0)
- **Mobile App:** Serial Bluetooth Terminal (Android)

## How to Build & Flash
1. Open the project in **Keil uVision 4** and enable **Create HEX File** under *Options for Target → Output*.
2. Build the project (`F7`) to generate the `.hex` file.
3. Disconnect `HC-05 TXD` from `P0.1` and remove the `USART (RS232/USB)` jumper before flashing.
4. Short the `J15` ISP jumper on the RhydoLABZ board, press **Reset (`SW4`)**, and flash the `.hex` file using **Flash Magic** (`9600` baud, `12 MHz`).
5. Remove the `J15` jumper, reconnect `HC-05`, and press **Reset (`SW4`)**.

## Output & Demo
![Hardware Setup](images/hardware_setup.jpg)
![Bluetooth Terminal Output](images/mobile_app_output.jpg)

