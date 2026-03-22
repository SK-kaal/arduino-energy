# Energy Monitor (Arduino)

An Arduino-based energy monitoring system that measures electrical current, calculates power consumption and estimated cost, and sends readings to a backend server over WiFi.

## Hardware Requirements

- **Arduino MKR WiFi 1010** (or compatible board with WiFiNINA)
- **Current sensor** connected to analog pin A2 (e.g., ACS712 or similar current sensing module)

## Wiring

| Component      | Arduino Pin |
|----------------|-------------|
| Current Sensor | A2          |

Ensure your current sensor is properly calibrated for your circuit and mains voltage.

## Dependencies

Install the following libraries via the Arduino Library Manager:

- **WiFiNINA** – WiFi connectivity
- **ArduinoHttpClient** – HTTP client for sending data to the server

SPI is included by default.

## Configuration

Before uploading, update these variables in `energy_monitor.ino`:

| Variable        | Description                          |
|-----------------|--------------------------------------|
| `ssid`          | Your WiFi network name               |
| `pass`          | Your WiFi password                   |
| `serverAddress` | IP address of your backend server    |
| `port`          | Server port (default: 5000)          |
| `mainsVoltage`  | Mains voltage in volts (default: 230)|
| `tariffPerKWh`  | Electricity rate per kWh             |

## How It Works

1. Connects to the configured WiFi network on startup.
2. Samples the current sensor for ~1 second to capture peak-to-peak readings.
3. Converts raw ADC values to current (Amps) using a scaling factor.
4. Calculates power (W) as `current × mainsVoltage`.
5. Estimates cost based on the configured tariff.
6. Sends a JSON payload to `POST /api/readings` every 5 seconds.

### JSON Payload Format

```json
{
  "deviceId": "mkr1010_01",
  "current": 1.25,
  "powerWatts": 287.50,
  "estimatedCost": 0.0704
}
```

## Backend Server

This sketch expects a backend server running at the configured address and port, with an endpoint:

```
POST /api/readings
Content-Type: application/json
```

The server should accept the JSON payload described above.

## Calibration

The `readCurrent()` function uses a scaling factor (`voltage * 10.0`) that may need adjustment based on your specific current sensor and circuit. Adjust this value if readings seem inaccurate.

## License

MIT
