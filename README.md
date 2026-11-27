# Programmable Device Usage Time Controller

An 8051-microcontroller-based programmable countdown time controller that regulates how long an electrical appliance remains powered ON, displaying real-time status on a **16×2 LCD** and automatically cutting off power via a **5V relay module** once the configured duration expires.

> **Course Project — Computer Architecture and Microcontroller (March 2025)** — Department of Electronics and Communication Engineering, **NSS College of Engineering, Palakkad**.

---

## Overview

Leaving household or industrial equipment running unattended wastes energy and poses safety risks. This system allows users to configure an operational time limit between **1 and 99 minutes** using push buttons, monitors elapsed time using **Timer 0 hardware interrupts**, and automatically de-energizes the connected load when the countdown completes.

### Key Highlights

- **8051 Architecture (`AT89C51` / `AT89S51` / `AT89C52`):** Written in Embedded C (`<reg52.h>`) with interrupt-driven 1-second timing.
- **16×2 Character LCD (`LM016L`):** Displays configured minute limits (`Limit: XX Mins`), live running status, and completion alerts (`Time's Up! / Device Disabled`).
- **Debounced Push-Button Controls:** Increment by `+1 min` or `+10 min` (up to `99` minutes), `Start`, and `Reset` at any time.
- **Transistor-Driven Relay Switching:** Controls an external load safely through a `BC547` NPN transistor and `5V` relay stage.

---

## Hardware Prototype

<p align="center">
  <img src="docs/images/hardware-prototype.jpg" alt="Programmable Device Usage Time Controller Hardware Prototype" width="520" />
  <br />
  <em>Working breadboard/perfboard prototype showing the 16×2 LCD ("Time's Up! / Device Disabled"), push-button keypad, contrast potentiometer, and 5V relay module</em>
</p>

---

## System Architecture

```mermaid
flowchart LR
    PWR[9V Battery + 5V Regulator] --> MCU[8051 MCU - AT89S51 / AT89C52]
    XTAL[11.0592 MHz Crystal] --> MCU
    BTN[4x Push Buttons: +1m, +10m, Start, Reset] -->|P1.0 - P1.3| MCU
    MCU -->|P2 Data & P0.0-P0.2 Ctrl| LCD[16x2 LCD Display]
    MCU -->|P1.6 + 10k Resistor| TR[BC547 NPN Driver]
    TR --> RELAY[5V Relay Module]
    RELAY --> LOAD[Connected AC/DC Load]
```

---

## Circuit Diagram & Pin Configuration

![Proteus Circuit Diagram](docs/images/circuit-diagram.jpg)

| Signal / Module | 8051 Pin | Direction | Description |
| :--- | :--- | :--- | :--- |
| LCD `D0`–`D7` | `P2.0`–`P2.7` | Output | 8-bit parallel data bus to 16×2 LCD (`LM016L`) |
| LCD `RS` | `P0.0` | Output | Register Select (with Port 0 pull-up pack `RP1`) |
| LCD `RW` | `P0.1` | Output | Read/Write (`0` = write mode) |
| LCD `EN` | `P0.2` | Output | Enable latch pulse |
| `+1 Minute` Button | `P1.0` | Input | Active-low; increments limit by 1 min (`< 99`) |
| `+10 Minutes` Button | `P1.1` | Input | Active-low; increments limit by 10 mins (`<= 89`) |
| `Start` Button | `P1.2` | Input | Active-low; enables relay (`RELAY_PIN = 0`) and starts Timer 0 |
| `Reset` Button | `P1.3` | Input | Active-low; stops timer, turns relay OFF (`RELAY_PIN = 1`), resets limit |
| Relay Control | `P1.6` | Output | Drives `BC547` base via `10 kΩ` resistor (`0` = ON, `1` = OFF) |
| Crystal Oscillator | `XTAL1`, `XTAL2` | Clock | `11.0592 MHz` crystal with two `22 pF` load capacitors |
| Reset Network | `RST` (Pin 9) | Input | `10 µF` capacitor to `Vcc` and `10 kΩ` pull-down to `GND` |

See [docs/hardware-and-circuit.md](docs/hardware-and-circuit.md) and [hardware/bill-of-materials.csv](hardware/bill-of-materials.csv) for full circuit and component details.

---

## How It Works

1. **Configure Duration:** On startup, the LCD displays `Device Timer` / `Limit: 00 Mins`. Press `+1 Min` (`P1.0`) or `+10 Min` (`P1.1`) to set any runtime from `1` to `99` minutes.
2. **Start Operation:** Pressing `Start` (`P1.2`) sets `RELAY_PIN = 0` to energize the connected load and enables **Timer 0** (`TR0 = 1`) in Mode 1 (16-bit timer).
3. **1-Second Interrupt Tick:**
   - Timer 0 is preloaded with `TH0 = 0x4C`, `TL0 = 0x00` (`19,456`).
   - With an `11.0592 MHz` crystal (`921,600 Hz` machine-cycle clock), `65,536 - 19,456 = 46,080` cycles equals **`50 ms`** per overflow interrupt.
   - Every `20` interrupts (`20 × 50 ms = 1 s`), `elapsed_seconds` increments and the LCD updates.
4. **Auto Cutoff / Reset:**
   - When `elapsed_seconds >= time_limit * 60`, the ISR sets `RELAY_PIN = 1` to switch off the device and displays `Time's Up! / Device Disabled`.
   - Pressing `Reset` (`P1.3`) at any point halts Timer 0, disables the relay, and resets the timer to `00 Mins`.

---

## Repository Structure

```text
programmable-device-usage-time-controller/
├── firmware/
│   └── main.c                         # Embedded C (8051 / Keil C51) time controller firmware
├── docs/
│   ├── images/
│   │   ├── circuit-diagram.jpg        # Proteus circuit schematic
│   │   └── hardware-prototype.jpg     # Real-world breadboard/perfboard prototype
│   └── hardware-and-circuit.md        # Pinout, clock/reset network, and relay driver notes
├── hardware/
│   └── bill-of-materials.csv          # Hardware components list
├── .gitignore
└── README.md
```

---

## Building & Flashing

1. Clone this repository:
   ```bash
   git clone https://github.com/padmapriyacj06-bit/programmable-device-usage-time-controller.git
   ```
2. Open **Keil µVision** (or another C51-compatible toolchain), create a target for **AT89C51 / AT89S51 / AT89C52** at `11.0592 MHz`, and add `firmware/main.c`.
3. Build the `.hex` file and flash it to the microcontroller (or load the `.hex` file into **Proteus** for simulation).

> **Firmware Note:** The project report's code listing declared prototypes and call sites for `delay_ms()` and `update_lcd_digits_only()` without printing their function bodies; both helpers have been implemented in `firmware/main.c` so the firmware compiles cleanly.

---

## Applications

- **Energy Conservation:** Prevents appliances from running longer than required.
- **Home Automation:** Timed control of lights, fans, heaters, and battery chargers.
- **Industrial & Laboratory Use:** Automated runtime limits for bench equipment and machinery.

---

## Authors

**Project Team (B.Tech ECE, 2025):**
- **Muhsina K K**
- **Sreehari S**
- **Padmapriya C J**
- **Krishnendhu P P**
