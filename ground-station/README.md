# Ground station

Place the Arduino Nano receiver and serial-bridge code in this directory. It receives the CanSat's 433 MHz transmission through the SRX882, validates packets using the RadioHead receive path, and forwards parsed telemetry to a PC over USB serial.

## Intended configuration

- MCU: Arduino Nano
- Receiver: SRX882, configured for the payload's 433 MHz ASK/OOK link
- Radio library/settings: RadioHead `RH_ASK`, matching the transmitter's bitrate and packet format
- USB serial: 115200 baud

Add source files, wiring/pin assignments, dependency versions, upload instructions, and sample serial output. Ensure the binary packet layout and output labels match [`../docs/telemetry-protocol.md`](../docs/telemetry-protocol.md).
