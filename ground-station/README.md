# Ground station

`cansatGSp1/cansatGSp1.ino` receives packed telemetry through an SRX882
433 MHz radio, validates the packet size with the RadioHead receive path, and
forwards labeled frames to a PC over USB serial.

## Intended configuration

- MCU: Arduino Nano
- Receiver: SRX882, configured for the payload's 433 MHz ASK/OOK link
- Radio library/settings: RadioHead `RH_ASK`, matching the transmitter's bitrate and packet format
- USB serial: 115200 baud

## Packet compatibility

The packet layout is defined in
[the telemetry protocol](../docs/telemetry-protocol.md). That layout must match
the actual transmitter firmware exactly, including field order and float
representation.


