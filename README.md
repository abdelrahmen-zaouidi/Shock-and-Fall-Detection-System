# Shock and Fall Detection System

Embedded shock and fall detection prototype for elevator safety monitoring. The project uses an Arduino Nano and an ADXL335 analog accelerometer to detect abnormal free-fall and high-impact events, then activates local visual and audible alarms.

This repository currently contains a Proteus simulation, PCB/schematic assets, academic report material, and a portable Arduino CLI build path for firmware validation.

## Project Overview

Elevator cabins can experience abnormal acceleration during mechanical failure, impact, unsafe vibration, or structural incidents. This project measures acceleration on three axes, calculates the resulting G-force, and classifies the current state as normal, fall, shock, or sensor fault.

The design is intentionally simple and low-cost:

- Arduino Nano ATmega328P for local signal processing
- ADXL335 analog accelerometer for X/Y/Z acceleration
- LED indicator for visual alarm
- Passive buzzer for audible alarm
- Proteus simulation and PCB design artifacts

## Architecture

```text
ADXL335 X/Y/Z outputs
        |
        v
Arduino Nano analog inputs
        |
        v
Signal conversion -> G-force magnitude -> threshold classification
        |
        +--> LED alarm
        +--> Buzzer alarm
        +--> Serial diagnostic event output
```

For production elevator platforms, this local detector should be treated as an edge safety sensor. Network ingestion should be added through an ESP32, industrial gateway, or other supervised controller:

```text
Sensor node -> MQTT events -> digital twin / SCADA backend -> maintenance workflow
```

See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) for the current design and recommended production evolution.

## Features

- Reads analog acceleration from ADXL335 X, Y, and Z outputs.
- Computes vector magnitude in G units.
- Detects possible free-fall when total acceleration drops below the configured threshold.
- Detects shock/impact when total acceleration exceeds the configured threshold.
- Activates LED and buzzer alarms.
- Provides serial diagnostic output for testing.
- Preserves the original Proteus simulation project.
- Adds a portable Arduino CLI firmware target for repeatable CI validation.

## Repository Structure

```text
.
|-- DETECTION_CHOC_CHUTE/
|   |-- DETECTION_CHUTE_CHOC_CODE/
|   |   `-- DETECTION_CHUTE_CHOC_CODE.ino   # Original Proteus-oriented sketch
|   |-- PROTEUS/                            # Proteus simulation and PCB files
|   |-- DETECTION_CHUTE_CHOC.pdf            # Academic report
|   |-- SCHEMA.png                          # Circuit schematic image
|   `-- DESSIN_PCB.png                      # PCB layout image
|-- firmware/
|   `-- arduino-nano-adxl335/
|       `-- arduino-nano-adxl335.ino        # Portable Arduino CLI sketch
|-- docs/
|   |-- ARCHITECTURE.md
|   |-- FIRMWARE.md
|   |-- LICENSE_RECOMMENDATION.md
|   `-- REPOSITORY_AUDIT.md
`-- .github/
    |-- workflows/arduino-ci.yml
    |-- ISSUE_TEMPLATE/
    `-- pull_request_template.md
```

## Stack

- Hardware: Arduino Nano ATmega328P, ADXL335, LED, passive buzzer
- Simulation: Proteus 8 Professional / ARES
- Firmware: Arduino C/C++
- Validation: Arduino CLI, GitHub Actions

## Configuration

The portable firmware keeps the same core thresholds as the academic prototype:

| Setting | Default | Purpose |
| --- | ---: | --- |
| `V_REF` | `5.0` | ADC reference voltage |
| `ZERO_G_VOLTAGE` | `1.65` | ADXL335 zero-g voltage |
| `SENSITIVITY_V_PER_G` | `0.330` | ADXL335 voltage sensitivity |
| `FALL_THRESHOLD_G` | `0.5` | Fall/free-fall threshold |
| `SHOCK_THRESHOLD_G` | `3.0` | Shock/impact threshold |
| `SAMPLE_INTERVAL_MS` | `100` | Sampling interval |
| `ALERT_HOLD_MS` | `1500` | Minimum alarm hold time |

No environment variables are required for the current embedded firmware. Any future connected version should keep broker addresses, credentials, and device identifiers outside source code.

## Setup

Install Arduino CLI and the AVR core:

```bash
arduino-cli core update-index
arduino-cli core install arduino:avr
```

Compile the portable firmware:

```bash
arduino-cli compile --fqbn arduino:avr:nano firmware/arduino-nano-adxl335
```

Upload to an Arduino Nano:

```bash
arduino-cli upload -p <serial-port> --fqbn arduino:avr:nano firmware/arduino-nano-adxl335
```

Replace `<serial-port>` with the board port, for example `COM5` on Windows or `/dev/ttyUSB0` on Linux.

## Local Development

1. Keep the original Proteus project under `DETECTION_CHOC_CHUTE/` intact.
2. Use `firmware/arduino-nano-adxl335/` for portable firmware changes.
3. Compile with Arduino CLI before opening a pull request.
4. Update documentation when changing thresholds, pins, or behavior.

## Docker

Docker is not required for the current repository because this is an embedded hardware and Proteus simulation project. A container can be added later for documentation tooling or reproducible firmware builds, but it should not replace hardware-in-the-loop validation.

## Deployment

Deployment means flashing the compiled firmware to the target Arduino Nano and validating the detector against controlled acceleration test cases. For real elevator deployments, this prototype must be extended with:

- calibrated sensor mounting,
- supervised power and wiring,
- watchdog/restart behavior,
- event logging,
- maintenance workflow integration,
- safety validation against local regulations.

This repository is not a certified safety controller.

## Screenshots and Diagrams

Available assets:

- Schematic: `DETECTION_CHOC_CHUTE/SCHEMA.png`
- PCB layout: `DETECTION_CHOC_CHUTE/DESSIN_PCB.png`
- Academic report: `DETECTION_CHOC_CHUTE/DETECTION_CHUTE_CHOC.pdf`

## Troubleshooting

### `core.h: No such file or directory`

The original sketch is generated for Proteus VSM and depends on Proteus-specific headers. Use the portable sketch under `firmware/arduino-nano-adxl335/` for Arduino CLI builds.

### False alerts during testing

Verify ADXL335 power, ground, analog wiring, sensor orientation, and zero-g voltage. Mechanical mounting and vibration isolation strongly affect readings.

### No buzzer output

Confirm the buzzer is connected to the configured output pin and supports the frequency generated by `tone()`.

## Roadmap

- Add hardware calibration procedure.
- Add test cases for threshold behavior.
- Add structured event output for MQTT gateway integration.
- Document Proteus simulation workflow.
- Validate PCB design rules and manufacturing outputs.
- Add release tags once the firmware reaches a stable baseline.

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md).

## Security

See [SECURITY.md](SECURITY.md). Do not commit credentials, private keys, broker passwords, or machine-local project files.

## License

No open-source license is currently declared. Until a license is chosen by the maintainers, reuse rights are not granted by default. See [docs/LICENSE_RECOMMENDATION.md](docs/LICENSE_RECOMMENDATION.md) for a recommendation.
