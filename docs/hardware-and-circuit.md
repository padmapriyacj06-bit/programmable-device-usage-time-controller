# Hardware and Circuit Design

## Microcontroller & Clock / Reset Network

- **MCU:** 8051 family (`AT89C51` / `AT89S51` / `AT89C52`), with `EA` (Pin 31) tied to `Vcc` for internal program memory execution.
- **Oscillator (`X1`):** `11.0592 MHz` quartz crystal across `XTAL1` (Pin 19) and `XTAL2` (Pin 18) with two `22 pF` ceramic capacitors (`C1`, `C2`) to ground.
- **Power-On / Manual Reset:** `10 µF` electrolytic capacitor (`C3`) from `Vcc` to `RST` (Pin 9) with a `10 kΩ` pull-down resistor (`R1`) to `GND` and reset push button.

## Display & Pull-Up Configuration

- **16×2 LCD (`LM016L`):**
  - Data pins `D0`–`D7` connected directly to Port 2 (`P2.0`–`P2.7`).
  - Control pins `RS`, `RW`, `EN` connected to `P0.0`, `P0.1`, `P0.2`.
  - Port 0 uses an external 8-pin pull-up resistor network (`RP1`) since Port 0 on the 8051 is open-drain.
  - Potentiometer connected to `VEE` adjusts LCD contrast.

## Push Button Inputs

- Four tactile switches connected between `P1.0`–`P1.3` and `GND` with external pull-up resistors (`10 kΩ` to `Vcc`):
  - `P1.0`: `+1 Minute`
  - `P1.1`: `+10 Minutes`
  - `P1.2`: `Start`
  - `P1.3`: `Reset`

## Relay Driver Stage

- `P1.6` drives the base of an NPN switching transistor (`Q1: BC547`) through a `10 kΩ` base resistor (`R5`).
- `Q1` energizes the `5V` relay coil (`RL1`), which switches the external load circuit (`L1`).
- Note: In `firmware/main.c`, `RELAY_PIN = 0` turns the load ON when `start_device()` runs and `RELAY_PIN = 1` turns it OFF when the timer expires or resets (compatible with active-low relay modules or inverted driver wiring).
