#include <Wire.h>
#include <BH1750.h>
#include <Adafruit_BME280.h>

BH1750 lightMeter;
Adafruit_BME280 bme;

#define MQ7_PIN 1

#define GREEN_LED 2
#define YELLOW_LED 3
#define RED_LED 4

void setup() {

  Serial.begin(115200);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  Wire.begin(8, 9);

  lightMeter.begin();

  bme.begin(0x76);

  Serial.println("SYSTEM START");
}

void loop() {

  int gasValue = analogRead(MQ7_PIN);

  float lux = lightMeter.readLightLevel();

  float temperature = bme.readTemperature();

  float humidity = bme.readHumidity();

  String status = "NORMAL";

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(RED_LED, LOW);

  if (
      gasValue >= 2000 ||
      temperature >= 40 ||
      temperature <= 10 ||
      humidity >= 80
     ) {

    status = "DANGER";

    digitalWrite(RED_LED, HIGH);

  }

  else if (
      gasValue >= 1000 ||
      lux <= 30 ||
      temperature >= 30 ||
      humidity >= 65
     ) {

    status = "WARNING";

    digitalWrite(YELLOW_LED, HIGH);

  }

  else {

    status = "NORMAL";

    digitalWrite(GREEN_LED, HIGH);

  }

  Serial.print(gasValue);
  Serial.print(",");

  Serial.print(lux);
  Serial.print(",");

  Serial.print(temperature);
  Serial.print(",");

  Serial.print(humidity);
  Serial.print(",");

  Serial.println(status);

  delay(2000);
}