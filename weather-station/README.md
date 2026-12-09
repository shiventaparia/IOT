# Secure IoT Weather Monitoring Platform
The ESP32 reads a DHT11 on GPIO 22 every five seconds, displays temperature and relative humidity on the 320 x 240 TFT, and sends numeric JSON on home/weather to AWS IoT Core using mutual TLS. Node-RED subscribes to this topic and forwards valid readings to the ThingsBoard device Weather station. MQTTX is the independent test client.

## Firmware
Open WeatherStation/WeatherStation.ino in Arduino IDE. Select your ESP32 board. Install PubSubClient, Adafruit DHT sensor library with Adafruit Unified Sensor, and TFT_eSPI. Retain the TFT_eSPI driver and pin setup used by your original ESP32_Weather_MQTT_Marquee sketch. Supply 3.3 V, common ground and GPIO 22 for the DHT11 module data pin. The display routines and five-second sampling interval come from your original sketch.
Run .\configure-local.ps1 in PowerShell from the project directory to reuse the certificates, endpoint, MQTT client ID and Wi-Fi settings from your AWS_TLS_secure sketch. Alternatively fill station_config.h on your machine. Use your AWS IoT data endpoint, authorized MQTT client ID, Amazon root CA, device certificate and matching private key. Use C++ raw string literals for multiline PEM files. Keep the configured header out of shared copies. The device waits for Wi-Fi and clock synchronization before connecting. Open Serial Monitor at 115200. A valid reading updates the TFT even while AWS is offline. Offline samples are not replayed.

## Node-RED
Import node-red-flow.json. Edit the AWS input broker and enter your AWS endpoint. Configure its TLS settings with the CA and a bridge certificate/key pair. The bridge policy needs Connect for weather-aws-bridge, Subscribe on the home/weather topic filter and Receive on that topic. The ESP32 policy needs Connect for its device ID and Publish on home/weather. Use distinct client IDs.
In the ThingsBoard output broker, use the MQTT host shown in the Weather station device connectivity panel, port 8883, TLS certificate verification enabled, and its device access token as username with blank password. Deploy locally. Both MQTT nodes should show connected. The output publishes to v1/devices/me/telemetry. Keep the bridge running during a demo.

## MQTTX acceptance test
1. In MQTTX Desktop create an MQTT 3.1.1 connection to your AWS ATS endpoint, port 8883. Enable SSL/TLS, certificate verification and two-way authentication. Select the Amazon root CA and your observer certificate and matching private key. Use a unique client ID authorized by its IoT policy.
2. Subscribe to home/weather before powering the station. Look for numeric JSON such as {"temperature":27.0,"humidity":58.0}. This example illustrates the format. Use readings from your hardware to verify operation.
3. Compare the next MQTTX message with Serial Monitor and the TFT. In ThingsBoard open Weather station  Latest telemetry. Check both keys and their timestamps against MQTTX. Refresh the dashboard and compare the Latest column. Average can differ as it covers the selected window.
4. If MQTTX receives readings but ThingsBoard stays blank, inspect the two Node-RED broker connection indicators, input JSON type, ThingsBoard device token and exact lowercase field names. If neither client sees data, check the AWS policies, certificate status, client IDs and clock synchronization first.

## Dashboard
https://thingsboard.cloud/dashboards/all/a8a7c990-8b7c-11f1-8b3b-037118875eb0

The Temperature & humidity trends chart reads the device Weather station directly. Temperature uses the telemetry key temperature (�C), and relative humidity uses humidity (% RH). Its rolling one-hour window now shows both average and latest values. Blank cells indicate no displayed samples in the window. The alarms table has its own 30-day window. The RESTART button is a separate pre-existing control; this firmware does not implement a restart RPC.

## Verification
The chart settings were verified after a dashboard reload. The local flow is supplied for import. ESP32 upload, real MQTTX traffic and end-to-end cloud delivery require a configured station and running bridge.

## Dashboard appearance
The deployed ThingsBoard dashboard uses the gradient and widget accents in dashboard.css. To reuse the design, paste the stylesheet into Dashboard settings → Advanced settings → Dashboard CSS. For manual firmware configuration, copy station_config.example.h to WeatherStation/station_config.h.
