#include <DHT.h>
#include <ESP32Servo.h>

#define DHTPIN 16
#define DHTTYPE DHT11
#define SERVO_PIN 18

DHT dht(DHTPIN, DHTTYPE);
Servo servo;

const int STOP_US = 1500;
const int MOVE_MS = 150;
bool windowOpen = false; // Start with the model closed.

void setup() {
  Serial.begin(115200);
  dht.begin();
  servo.attach(SERVO_PIN);
  servo.writeMicroseconds(STOP_US);
  delay(3000);
}

void loop() {
  delay(2000);
  float t = dht.readTemperature();
  if (isnan(t) || !servo.attached()) {
    Serial.println("Check DHT11 or servo");
    return;
  }

  Serial.println(t);
  if (!windowOpen && t >= 30) {
    servo.writeMicroseconds(STOP_US + 100);
    delay(MOVE_MS);
    servo.writeMicroseconds(STOP_US);
    windowOpen = true;
    Serial.println("OPEN command sent");
  } else if (windowOpen && t <= 28) {
    servo.writeMicroseconds(STOP_US - 100);
    delay(MOVE_MS);
    servo.writeMicroseconds(STOP_US);
    windowOpen = false;
    Serial.println("CLOSE command sent");
  }
}
