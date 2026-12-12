# ESP32 weather station

A DHT11 measures air temperature and relative humidity. The ESP32 displays each reading on an ILI9341 screen and publishes it to AWS IoT Core over mutual TLS. Node-RED validates the data and forwards it to ThingsBoard.

[Build and test the station](weather-station/) · [Firmware](weather-station/WeatherStation/WeatherStation.ino) · [Node-RED flow](weather-station/node-red-flow.json)

![Original ThingsBoard dashboard with temperature and humidity gauges, trend chart and alarms](weather-station/dashboard.png)

Dashboard export from December 2026. The gauges show stored values and the selected hour has no plotted samples.
