# Telemetry protocol

This document records the intended interface based on the project notes. Treat the details as provisional until checked against the ESP8266 firmware and Arduino Nano parser.

## Radio link

- Modules: STX882 transmitter and SRX882 receiver
- Frequency/modulation: 433 MHz ASK/OOK
- Library/settings: RadioHead `RH_ASK`, 1000 bps
- Expected rate: about 2 packets per second (roughly every 500–650 ms)
- Error check: RadioHead's built-in 16-bit CRC

## Binary packet (CanSat to ground station)

The planned packed C++ structure starts with a `uint16_t packetId`, followed by float telemetry values:

| Order | Field | Units |
| --- | --- | --- |
| 1 | `packetId` | packet counter |
| 2 | `temperature` | °C |
| 3 | `humidity` | %RH |
| 4 | `pressure` | hPa |
| 5 | `altitude` | m (derived estimate) |
| 6 | `gasResistance` | kΩ |
| 7–9 | `accelX`, `accelY`, `accelZ` | m/s² |
| 10–12 | `gyroX`, `gyroY`, `gyroZ` | °/s |

### Packet-size check required

The ground-station receiver defines a packed 46-byte structure:

```text
uint16_t + eleven float values = 2 + 44 = 46 bytes
```

This layout is based on the uploaded receiver source. It has not been confirmed
against an uploaded sensor payload transmitter.

Verify the maximum message length for the exact RadioHead `RH_ASK` version in use.
The common default limit is 27 bytes, so the listed full packet may need a
compact representation or multiple messages. Do not silently truncate or change
field order: update both transmitter and receiver together and document the
final format here.

The receiver and transmitter must agree on field order, types, packing, units, and any compact encoding. Avoid sending raw compiler-dependent structs across different architectures without checking their layout and float representation.

## Ground station to PC (USB serial)

The Arduino Nano forwards human-readable, pipe-delimited labeled frames at 115200 baud. The intended labels are:

```text
Recv #<ID> | Temp: <value> | Hum: <value> | Pressure: <value> | Altitude: <value> | Gas: <value> | AccelX: <value> | AccelY: <value> | AccelZ: <value> | GyroX: <value> | GyroY: <value> | GyroZ: <value>
```

The Web Serial dashboard parses this output. Keep labels and delimiter behavior synchronized between the Arduino code and dashboard parser.

## To finalize

- Copy the exact struct and `sizeof` result from the firmware.
- Record the RadioHead version and configured maximum message length.
- Confirm which sensor fields are included in each packet and how altitude is calculated.
- Add representative captured frames, including invalid/missing-value behavior.
- Verify receiver parsing against packets from the actual transmitter.
