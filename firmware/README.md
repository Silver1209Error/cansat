# ESP8266 payload firmware

Place the CanSat transmitter firmware in this directory. The firmware reads the environmental sensor and MPU6050, assigns a packet ID, and transmits telemetry using the STX882 radio module.

## Intended configuration

- MCU: ESP8266
- Environmental module: CJMCU-680 (confirm exact sensor variant)
- Motion sensor: MPU6050
- Radio: STX882, 433 MHz ASK/OOK
- Radio library/settings: RadioHead `RH_ASK`, 1000 bps
- Target telemetry interval: approximately 500–650 ms

Add the source files, dependency/library versions, board selection, pin map, calibration notes, and build/upload instructions here. Keep the final packet structure and its verified size in sync with [`../docs/telemetry-protocol.md`](../docs/telemetry-protocol.md).
