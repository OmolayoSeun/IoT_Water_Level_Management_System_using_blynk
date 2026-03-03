#define BLYNK_PRINT Serial

#define BLYNK_TEMPLATE_ID "TMPL6g4U4QkDq"
#define BLYNK_TEMPLATE_NAME "IOT Water Magement System"
#define BLYNK_AUTH_TOKEN "L0w6P_oIAVAhj4kMYdP7tvr81QgRdFAZ"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

char ssid[] = "Tbliss 14 pro";
char pass[] = "Tbliss$ml";

int trigger = D2;
int echo = D3;
int connected = D5;
int disconnected = D6;
int pump = D8;
int waterLevel;
float reservoirHeight = 14;

WidgetLED pumpState(V0);


void setup() {
  Serial.begin(115200);

  pinMode(connected, OUTPUT);
  pinMode(disconnected, OUTPUT);
  pinMode(pump, OUTPUT);

  pinMode(trigger, OUTPUT);
  pinMode(echo, INPUT);

  digitalWrite(disconnected, HIGH);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  connectedFunc();

  Serial.println("");
  Serial.println("WiFi Connected");

  //updataPumpStatus();
}

void connectedFunc() {
  digitalWrite(disconnected, LOW);
  digitalWrite(connected, HIGH);
}
void disconnectedFunc() {
  digitalWrite(disconnected, HIGH);
  digitalWrite(connected, LOW);
}
float getWaterLevel() {

  digitalWrite(trigger, LOW);
  delayMicroseconds(2);

  digitalWrite(trigger, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigger, LOW);

  return (pulseIn(echo, HIGH) * 0.034 / 2.0);
}
void onPump() {
  digitalWrite(pump, HIGH);
  Serial.println("PUMP HAS BEEN TURNED ON");
}
void offPump() {
  digitalWrite(pump, LOW);
  Serial.println("PUMP HAS BEEN TURNED OFF");
}

int  mapValue(float x, float in_min, float in_max, float out_min, float out_max) {
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}


BLYNK_WRITE(V0) {
  int buttonState = param.asInt();

  if (buttonState == 1) {
    onPump();
  } else {
    offPump();
  }
}

void loop() {
  Blynk.run();

  waterLevel = mapValue(getWaterLevel(), reservoirHeight, 3, 0, 100);


  if (waterLevel <= 20) {
    onPump();
    pumpState.on();
  } else if (waterLevel > 90) {
    offPump();
    pumpState.off();
  }
  Blynk.virtualWrite(V1, waterLevel);
  Blynk.virtualWrite(V2, waterLevel);
  Serial.println(waterLevel);

  if (WiFi.status() == WL_CONNECTED) {
    connectedFunc();
  } else {
    disconnectedFunc();
  }
  delay(1500);
}
