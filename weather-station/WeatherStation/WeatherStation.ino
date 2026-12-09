#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <TFT_eSPI.h>
#include <time.h>
#include "station_config.h"
DHT dht(22,DHT11);
TFT_eSPI tft;
WiFiClientSecure tls;
PubSubClient mqtt(tls);
void drawStaticUI()
{

    tft.setCursor(30,10);
    tft.setTextColor(TFT_YELLOW,TFT_BLACK);
    tft.setTextSize(4);
    tft.print("WEATHER INFO");

    tft.setTextSize(2);

    tft.setCursor(20,80);
    tft.setTextColor(TFT_GREEN,TFT_BLACK);
    tft.print("TEMPERATURE - ");

    tft.setCursor(20,130);
    tft.setTextColor(TFT_BLUE,TFT_BLACK);
    tft.print("HUMIDITY - ");

    tft.drawFastHLine(0,195,320,TFT_DARKGREY);
}

void updateReadings(float temperature,float humidity)
{
    tft.fillRect(190,80,120,25,TFT_BLACK);
    tft.setCursor(190,80);
    tft.setTextColor(TFT_GREEN,TFT_BLACK);
    tft.setTextSize(2);
    tft.print(temperature);
    tft.print(" C");

    tft.fillRect(150,130,140,25,TFT_BLACK);
    tft.setCursor(150,130);
    tft.setTextColor(TFT_BLUE,TFT_BLACK);
    tft.setTextSize(2);
    tft.print(humidity);
    tft.print(" %");
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  drawStaticUI();
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NAME,WIFI_PASS);
  configTime(0,0,"pool.ntp.org","time.google.com");
  tls.setCACert(ROOT_CA);
  tls.setCertificate(DEVICE_CERT);
  tls.setPrivateKey(DEVICE_KEY);
  mqtt.setServer(AWS_HOST,8883);
}
void loop() {
  static unsigned long lastConnect=0,lastSample=0;
  unsigned long now=millis();
  if (!mqtt.connected() && now-lastConnect>=10000 && WiFi.isConnected() && time(nullptr)>1700000000) {
    lastConnect=now;
    mqtt.connect(DEVICE_ID);
  }
  mqtt.loop();
  if (now-lastSample<5000) return;
  lastSample=now;
  float h=dht.readHumidity(), t=dht.readTemperature();
  tft.fillRect(0,200,320,40,TFT_BLACK);
  tft.setCursor(10,210);
  tft.setTextSize(2);
  if (isnan(h) || isnan(t)) {
    tft.print("Sensor read failed");
    return;
  }
  updateReadings(t,h);
  char payload[96];
  snprintf(payload,sizeof(payload),"{\"temperature\":%.1f,\"humidity\":%.1f}",t,h);
  bool sent=mqtt.connected() && mqtt.publish("home/weather",payload);
  tft.setCursor(10,210);
  tft.print(sent ? "AWS: published" : "Local display only");
  Serial.println(payload);
}