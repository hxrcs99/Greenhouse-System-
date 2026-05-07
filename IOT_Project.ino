#include <DHT.h>
#include <SoftwareSerial.h>

#define DHTPIN 2
#define DHTTYPE DHT11
#define RELAY_PIN 8

SoftwareSerial BT(10, 11); // RX, TX
DHT dht(DHTPIN, DHTTYPE);

const float TEMP_ON = 30.0;
const float TEMP_OFF = 28.0;
const float HUM_ON = 75.0;
const float HUM_OFF = 65.0;

int autoMode = 1;
int fanState = 0;

void setFan(int on) {
  fanState = on;
  if (on == 1) {
    digitalWrite(RELAY_PIN, LOW);   // active LOW relay
  } else {
    digitalWrite(RELAY_PIN, HIGH);
  }
}

void setup() {
  Serial.begin(9600);
  BT.begin(9600);
  dht.begin();

  pinMode(RELAY_PIN, OUTPUT);
  setFan(0);

  BT.println("Greenhouse Ready");
  Serial.println("Greenhouse Ready");
}

void loop() {
  if (BT.available()) {
    String cmd = BT.readStringUntil('\n');
    cmd.trim();
    cmd.toUpperCase();

    if (cmd == "ON") {
      autoMode = 0;
      setFan(1);
      BT.println("MODE:MANUAL,FAN:ON");
    } else if (cmd == "OFF") {
      autoMode = 0;
      setFan(0);
      BT.println("MODE:MANUAL,FAN:OFF");
    } else if (cmd == "AUTO") {
      autoMode = 1;
      BT.println("MODE:AUTO");
    }
  }

  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    BT.println("Sensor Error");
    Serial.println("Sensor Error");
    delay(2000);
    return;
  }

  if (autoMode == 1) {
    if (fanState == 0) {
      if (t >= TEMP_ON) {
        setFan(1);
      } else if (h >= HUM_ON) {
        setFan(1);
      }
    } else {
      if (t <= TEMP_OFF) {
        if (h <= HUM_OFF) {
          setFan(0);
        }
      }
    }
  }

  BT.print("T:");
  BT.print(t, 1);
  BT.print(",H:");
  BT.print(h, 1);
  BT.print(",FAN:");
  if (fanState == 1) {
    BT.println("ON");
  } else {
    BT.println("OFF");
  }

  Serial.print("T:");
  Serial.print(t, 1);
  Serial.print(",H:");
  Serial.print(h, 1);
  Serial.print(",FAN:");
  if (fanState == 1) {
    Serial.println("ON");
  } else {
    Serial.println("OFF");
  }

  delay(2000);
}