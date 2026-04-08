#define AP_SSID "Andry21"
#define AP_PASS "sac210376"
#include <GyverPortal.h>
GyverPortal ui;
#define DHTPIN 13 
#define DHTTYPE DHT11
#include "DHT.h"
DHT dht(DHTPIN, DHTTYPE);

float tempVal, humiVal, lightVal;

void build() {
  GP.BUILD_BEGIN();
  GP.THEME(GP_DARK);
  GP.UPDATE("temp, humi, light");
  GP.TITLE("Weather Monitoring");
  GP.HR();
  GP.LABEL_BLOCK("Temperature: ");
  GP.LABEL("", "temp"); GP.BREAK();
  GP.LABEL_BLOCK("Humidity: ");
  GP.LABEL("", "humi"); GP.BREAK();
  GP.LABEL_BLOCK("Light: ");
  GP.LABEL("", "light"); GP.BREAK();
  GP.BUILD_END();
}

void action() {
  if (ui.update()) {
    ui.updateFloat("temp", tempVal);
    ui.updateFloat("humi", humiVal);
    ui.updateFloat("light", lightVal);
  }
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  WiFi.mode(WIFI_STA);
  WiFi.begin(AP_SSID, AP_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(WiFi.localIP());

  ui.attachBuild(build);
  ui.attach(action);
  ui.start();
}


void loop() {
  ui.tick();
  static uint32_t tmr;
  if (millis() - tmr >= 500) {
    tmr = millis();
    tempVal = dht.readTemperature();
    Serial.print(String(tempVal) + " ");
    humiVal = dht.readHumidity();
    Serial.print(String(humiVal) + " ");
    lightVal = map(analogRead(35),0,4095,0,1023);
    Serial.println(lightVal);
  }
}
