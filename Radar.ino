#include <Servo.h>

// Pin definitions
#define TRIG_PIN D1
#define ECHO_PIN D2
#define SERVO_PIN D5

Servo radarServo;

long duration;
int distance;

// Function to measure distance
int measureDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return 0;
  }

  distance = duration * 0.0343 / 2;

  return distance;
}

void setup() {

  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  radarServo.attach(SERVO_PIN);
}

void loop() {

  // Move servo from 0 to 180 degrees
  for (int angle = 0; angle <= 180; angle += 1) {

    radarServo.write(angle);
    delay(20);

    distance = measureDistance();

    Serial.print(angle);
    Serial.print(",");
    Serial.println(distance);

    delay(20);
  }

  // Move servo from 180 to 0 degrees
  for (int angle = 180; angle >= 0; angle -= 2) {

    radarServo.write(angle);
    delay(30);

    distance = measureDistance();

    Serial.print(angle);
    Serial.print(",");
    Serial.println(distance);

    delay(20);
  }
}
