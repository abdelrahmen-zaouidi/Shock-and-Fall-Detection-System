# Architecture

## Current Prototype

The current project is a local embedded detector:

```text
ADXL335 -> Arduino Nano -> threshold decision -> LED / buzzer / Serial
```

The Arduino reads three analog channels, converts voltage to G units, computes total acceleration, and compares the result against fall and shock thresholds.

## Data Flow

1. ADXL335 outputs analog voltages for X, Y, and Z axes.
2. Arduino Nano reads the three voltages through ADC pins.
3. Firmware converts raw ADC values into voltage.
4. Firmware converts voltage into acceleration in G units.
5. Firmware computes vector magnitude.
6. Firmware classifies the state:
   - `normal`
   - `fall`
   - `shock`
   - `sensor_fault`
7. LED, buzzer, and Serial output reflect the classified state.

## Current Boundaries

| Layer | Responsibility |
| --- | --- |
| Sensor | Physical acceleration measurement |
| Firmware | Conversion, classification, local alarm |
| Proteus | Simulation and PCB design assets |
| Documentation | Academic report and setup guidance |

## Production Evolution

For a production elevator monitoring platform, this detector should not directly become the user interface or decision engine. It should become an edge event source.

Recommended production flow:

```text
ADXL335 / IMU
  -> MCU firmware
  -> supervised gateway or ESP32
  -> MQTT event topic
  -> digital twin / backend state model
  -> SCADA dashboard and maintenance workflows
```

Recommended MQTT topic shape:

```text
elevator/{elevatorId}/events
```

Example JSON event:

```json
{
  "type": "shock",
  "totalG": 3.42,
  "axis": {
    "x": 0.12,
    "y": 0.31,
    "z": 3.40
  },
  "source": "shock-fall-detector",
  "firmwareVersion": "0.1.0"
}
```

## Reliability Considerations

Before real deployment, add:

- startup calibration,
- moving-window filtering,
- hysteresis,
- event latching,
- sensor disconnect detection,
- watchdog reset handling,
- brownout behavior validation,
- hardware-in-the-loop tests,
- safe integration with certified elevator controllers.
