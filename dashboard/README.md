# Telemetry dashboard

Open `index.html` in a Chromium-based browser and use **Connect serial** to
connect to the Arduino Nano serial device. The page uses the browser Web Serial
API and requires HTTPS or `localhost`.

The dashboard parses the pipe-delimited labeled frames emitted by
`ground-station/cansatGSp1/cansatGSp1.ino` at 115200 baud.

## Run locally

```bash
cd dashboard
python3 -m http.server 8000
```

Then open `http://localhost:8000`.

No build step or third-party package is required.

## Live dashboard

## Live overview

![Ground station live telemetry overview](images/dashboard-live-overview.png)

This view shows the connected serial link, live environmental readings,
accelerometer and gyroscope cards, and real-time telemetry charts.

## Motion and raw serial output

![Ground station motion charts and raw serial output](images/dashboard-motion-output.png)

This view shows accelerometer and gyroscope plots with the latest raw frames
received from the ground-station Arduino.
