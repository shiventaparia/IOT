# ESP32 weather station

[![Firmware build and telemetry checks](https://github.com/shiventaparia/IOT/actions/workflows/weather-station.yml/badge.svg)](https://github.com/shiventaparia/IOT/actions/workflows/weather-station.yml)

Every five seconds, the ESP32 samples a DHT11 and updates a 320 × 240 display. A separate Node-RED process forwards readings from AWS IoT Core to ThingsBoard. MQTTX lets you inspect the AWS messages independently of the dashboard.

[Original ThingsBoard dashboard](https://thingsboard.cloud/dashboards/all/a8a7c990-8b7c-11f1-8b3b-037118875eb0) · [Node-RED flow](node-red-flow.json) · [Firmware](WeatherStation/WeatherStation.ino)

![Original ThingsBoard weather station export](dashboard.png)

The image comes from the original December 2026 PDF export. The dashboard requires tenant access. The gauges can retain old readings while the one-hour chart is empty. Check **Latest telemetry** timestamps to establish freshness. The existing RESTART widget requires a separate RPC handler that this firmware does not implement.

## Reuse the dashboard

Download [the portable telemetry dashboard](dashboard.json) and import it from the ThingsBoard Dashboards page. Edit the **Station** entity alias to select your device if its name differs from **Weather station**. Save and verify both readings against the device timestamp. The template contains two latest-value cards and an hourly trend chart. It is an independent reconstruction for other tenants. The image above shows the original cloud layout, including its additional controls. Import compatibility still needs a live check.

## Data path

```mermaid
flowchart TD
  D[DHT11] -->|GPIO 22| E[ESP32]
  E -->|SPI| T[ILI9341 display]
  E -->|MQTT over mutual TLS| A[AWS IoT Core]
  A -->|home/weather| M[MQTTX observer]
  A -->|home/weather| N[Node-RED validation]
  N -->|MQTT over TLS| B[ThingsBoard]
```

## Run the offline check

From this directory, run `node test-flow.cjs` with Node.js 18 or newer. It exercises the actual function in the exported flow and checks topic routing. No credentials or hardware are needed.

## Wire and build

| Module | Signal | ESP32 GPIO |
|---|---|---|
| DHT11 module | Data | 22 |
| ILI9341 | MOSI / MISO / SCLK | 23 / 19 / 18 |
| ILI9341 | CS / DC / RESET | 15 / 2 / 4 |

Use common ground and 3.3 V logic. Match the TFT supply and backlight to the module. PlatformIO sets the display pins in [platformio.ini](platformio.ini).

1. From `weather-station`, copy `station_config.example.h` to `WeatherStation/station_config.h`. Fill in Wi-Fi, the AWS ATS hostname, the allowed client ID, the root CA, client certificate and matching private key. Use raw C++ string literals for multiline PEM values. Keep the populated header and compiled binaries private.
2. Run `pio run` with PlatformIO Core. Connect the ESP32, then run `pio run -t upload` and `pio device monitor` at 115200 baud.
3. Compare the TFT and serial readings. AWS connections require Wi-Fi and a synchronized clock. The station skips failed sensor reads and does not replay offline samples.

## Trace a reading

```json
{"temperature":27.0,"humidity":58.0}
```

This example uses degrees Celsius and percent relative humidity. Both fields must be numeric.

| Checkpoint | Setup and expected result |
|---|---|
| AWS IoT Core | Allow the device to connect and publish on `home/weather`. Give the bridge and observer distinct client IDs with Connect, Subscribe and Receive permissions for their respective client, topic filter and topic resources. |
| MQTTX | Connect to the ATS hostname on 8883 with MQTT 3.1.1, CA verification and an authorized client certificate and key. Subscribe to `home/weather`. Compare two consecutive messages with the serial output. |
| Node-RED | Import the flow, replace the AWS endpoint, and configure the bridge TLS certificate and key. Set the output broker to your ThingsBoard MQTT host on 8883, using the device token as username and a blank password. Deploy and check both connection indicators. |
| ThingsBoard | Confirm that `v1/devices/me/telemetry` updates both `temperature` and `humidity` on the **Weather station** device. Compare the chart’s Latest column with MQTTX. |

If MQTTX receives messages but timestamps stop advancing, check the bridge process and device token. To reuse the visual styling, paste [dashboard.css](dashboard.css) into Dashboard settings → Advanced settings → Dashboard CSS. The stylesheet controls appearance only.
