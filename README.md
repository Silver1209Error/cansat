# CanSat telemetry system

A can-sized miniature satellite prototype that measures atmospheric and motion data, transmits telemetry wirelessly, and presents the received readings at a ground station.

## Mission

Collect environmental and motion readings during flight and send them to a ground station in near real time. The planned measurements are temperature, relative humidity, pressure, estimated altitude, gas resistance, 3-axis acceleration, and 3-axis angular velocity.

## System overview

```text
CanSat payload                                      Ground station
┌──────────────────────┐   433 MHz ASK/OOK         ┌─────────────────────┐
│ ESP8266              │  ───────────────────────>  │ SRX882 receiver     │
│ CJMCU-680 / BME680*  │                            │ Arduino Nano        │── USB-UART ──> PC dashboard
│ MPU6050              │                            └─────────────────────┘
│ STX882 transmitter   │
└──────────────────────┘
```

*Confirm the exact sensor fitted to the CJMCU-680 board against its markings and firmware. The project notes refer to BME680 gas-heater measurements.

## Hardware

| Part | Role |
| --- | --- |
| ESP8266 | Reads sensors and creates telemetry packets |
| CJMCU-680 module | Environmental readings: temperature, humidity, pressure, and gas resistance (sensor dependent) |
| MPU6050 | 3-axis accelerometer and gyroscope |
| STX882 | 433 MHz ASK/OOK telemetry transmitter on the CanSat |
| SRX882 | 433 MHz receiver at the ground station |
| Arduino Nano | Receives radio packets and forwards readable frames to a PC |
| Antennas | Project notes specify a 17.3 cm quarter-wave antenna; confirm suitability for the actual module and local regulations |

## Telemetry link

- Radio: 433 MHz ASK/OOK using RadioHead `RH_ASK` at 1000 bps (project configuration).
- Cadence: approximately 2 Hz; project notes estimate 500–650 ms, including sensor measurement time.
- Over the air: packed binary `TelemetryPacket` with a packet ID and sensor fields; RadioHead provides its built-in CRC.
- Ground station to PC: USB-UART at 115200 baud, emitting labeled, pipe-delimited text frames for the Web Serial dashboard.
- The packet size and field layout still need to be verified against the actual firmware. See [Telemetry protocol](docs/telemetry-protocol.md) before relying on the stated byte count.

## Repository layout

```text
cansat/
├── dashboard/       # Web Serial telemetry dashboard
├── docs/            # Protocol and project documentation
├── firmware/        # ESP8266 payload firmware
├── ground-station/  # Arduino Nano receiver / USB serial bridge
└── hardware/        # KiCad schematic, PCB, and exported drawings
```

The starter READMEs describe what belongs in each directory. Add the prepared source code and KiCad files there when ready.

## Current status

- [x] CanSat mission and sensor set documented
- [x] KiCad schematic prepared (not yet added to this repository)
- [x] Firmware and ground-station code prepared (not yet added to this repository)
- [ ] Add firmware, ground-station, dashboard, and KiCad project files
- [ ] Verify radio packet length against the selected RadioHead version and actual struct
- [ ] Document wiring, pin assignments, calibration, and flight test procedure

## Safety and compliance

Check local radio-frequency rules before transmitting, including permitted band, power, antenna, and duty-cycle requirements. Test the radio link and payload on the ground before any flight. Secure the battery and payload, and follow the applicable launch-site and flight-safety rules.

## License

No license has been selected yet. Until one is added, normal copyright restrictions apply; do not assume the code or hardware files are open for reuse.