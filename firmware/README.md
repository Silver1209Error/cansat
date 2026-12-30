# ESP8266 payload firmware

The uploaded `cansatp1mod/cansatp1mod.ino` source is the **main-body motor
controller**: it reads RC throttle and steering channels and drives six motors.
Despite the directory name, the source comments identify it as an Arduino Nano
application rather than a sensor/telemetry transmitter.

## Intended payload configuration

- MCU: ESP8266
- Environmental module: CJMCU-680 
- Motion sensor: MPU6050
- Radio: STX882, 433 MHz ASK/OOK
- Radio library/settings: RadioHead `RH_ASK`, 1000 bps
- Target telemetry interval: approximately 500–650 ms

## Current limitation

The sensor and STX882 payload-transmitter firmware has not yet been provided.
Do not treat the motor-controller source as telemetry firmware. The directory
will remain here as uploaded hardware control code until a payload transmitter
is added or the code is moved to a more appropriate location.


