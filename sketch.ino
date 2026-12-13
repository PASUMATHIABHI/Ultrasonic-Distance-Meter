// Ultrasonic Distance Meter (Arduino Uno + HC-SR04 + 16x2 I2C LCD)
// Measures the distance to an object and shows it in cm.

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const int TRIG_PIN = 9;
const int ECHO_PIN = 10;

LiquidCrystal_I2C lcd(0x27, 16, 2);   // I2C address, columns, rows

// Returns the distance in cm, or -1 if no echo comes back
float readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);       // 10 us pulse starts a measurement
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000);  // wait max 30 ms
  if (duration == 0) return -1;

  // Sound travels 0.0343 cm per us; halve it for the round trip
  return duration * 0.0343 / 2;
}

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
}

void loop() {
  float distance = readDistance();

  lcd.clear();
  lcd.print("Distance:");
  lcd.setCursor(0, 1);                // second row

  if (distance < 0 || distance > 400) {   // sensor limit is about 400 cm
    lcd.print("Out of range");
    Serial.println("Out of range");
  } else {
    lcd.print(distance, 1);
    lcd.print(" cm");
    Serial.print("Distance: ");
    Serial.print(distance, 1);
    Serial.println(" cm");
  }
  delay(500);
}
