# Firmware Guide

## Firmware Variants

This repository contains two firmware paths:

| Path | Purpose |
| --- | --- |
| `DETECTION_CHOC_CHUTE/DETECTION_CHUTE_CHOC_CODE/DETECTION_CHUTE_CHOC_CODE.ino` | Original Proteus-oriented sketch |
| `firmware/arduino-nano-adxl335/arduino-nano-adxl335.ino` | Portable Arduino CLI sketch |

The original sketch is preserved for Proteus compatibility. The portable sketch is intended for repeatable command-line compilation and future firmware improvements.

## Pin Mapping

| Signal | Arduino Nano Pin |
| --- | --- |
| ADXL335 X | `A0` |
| ADXL335 Y | `A1` |
| ADXL335 Z | `A2` |
| LED | `D8` |
| Buzzer | `D9` |

## Detection Logic

The detector computes:

```text
totalG = sqrt(gX^2 + gY^2 + gZ^2)
```

Default classification:

| State | Condition |
| --- | --- |
| Normal | `0.5 <= totalG <= 3.0` |
| Fall | `totalG < 0.5` |
| Shock | `totalG > 3.0` |
| Sensor fault | Any analog input is near ADC rail |

## Build

```bash
arduino-cli core update-index
arduino-cli core install arduino:avr
arduino-cli compile --fqbn arduino:avr:nano firmware/arduino-nano-adxl335
```

## Serial Output

The portable firmware emits compact JSON-like diagnostic events over Serial when state changes:

```json
{"state":"shock","totalG":3.42,"x":0.12,"y":0.31,"z":3.40}
```

This is intentionally dependency-free and does not require ArduinoJson.

## Validation Notes

Threshold-only detection is suitable for a prototype, but not enough for production elevator safety. Before deployment, validate against controlled acceleration profiles and expected false-positive cases:

- normal travel,
- door operation vibration,
- motor startup and braking,
- passenger load changes,
- emergency stop,
- mechanical shock,
- sensor disconnect,
- power instability.
