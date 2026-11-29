# LED Current Bench

Three LEDs and one push button on a Blue Pill, with a custom two-layer PCB.

**Status:** Exercise

![3D render of the board](KiCad/board-3d.png)

## Overview

A button press switches between two modes: all LEDs on (measurement mode) and a running light (demo mode). The button uses an external interrupt with a non-blocking software debounce.

## Hardware

| Component | Role |
|---|---|
| STM32F103C8T6 (Blue Pill) | MCU, 8 MHz HSI clock |
| 3 x LED + 180 Ω resistor | Outputs |
| Push button 6 x 6 mm | Mode selection |
| 1x5 pin header, 2.54 mm (J1) | Link to the Blue Pill |

### Pin mapping

| Pin | Label | Function |
|---|---|---|
| PA0 | LED_RED | Output, push-pull |
| PA1 | LED_YELLOW | Output, push-pull |
| PA2 | LED_GREEN | Output, push-pull |
| PB0 | BTN_MODE | EXTI0, both edges, internal pull-up, active low |

## How it works

```
Edge on PB0 → interrupt stores the time → main loop reads the pin after 30 ms of stability → mode toggles on press
```

- Measurement mode (default): the three LEDs stay on.
- Demo mode: one LED at a time, 200 ms per step, timed with `HAL_GetTick()`.

## PCB

- Designed with KiCad 10: 50 x 35 mm, 2 layers, ground plane on the bottom layer, through-hole parts.
- ERC and DRC report no violations. The board has **not been manufactured yet**.
- [Schematic (PDF)](KiCad/Schematic.pdf)
- [Gerber and drill files](KiCad/fabrication/KiCad_BancLED-v1.zip)

## LED current

Estimate: I = (3.3 V - Vf) / 180 Ω ≈ 7 mA, assuming Vf ≈ 2.0 V. Not measured yet.

## Build and run

1. Open the folder in STM32CubeIDE (`File → Open Projects from File System…`).
2. Build, then flash with an ST-Link V2. See [`docs/setup.md`](../../../docs/setup.md).
3. Expected behavior: all LEDs on; each press switches the mode.

## Skills demonstrated

- GPIO output and external interrupt with HAL
- Software debounce and non-blocking timing
- Schematic capture, PCB layout and Gerber export with KiCad

## Notes and limitations

- LED colors in the schematic differ from the firmware labels on PA1 and PA2.
- No mounting holes on the PCB.