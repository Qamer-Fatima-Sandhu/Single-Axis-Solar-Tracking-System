#include <Servo.h>

Servo sg90;

// Pin Definitions (Aapke Exact Connections)
const int servoPin = 3;    // SG90 Servo Motor signal wire
const int ldr1Pin  = 5;    // Left LDR Sensor (DO)
const int ldr2Pin  = 6;    // Right LDR Sensor (DO)
const int ledPin   = 9;    // Sunlight Indicator LED (220Ω resistor ke saath)
const int solarPin = A0;   // Solar Plate (+) SP125*63

int pos = 90;              // Shuru mein panel bilkul seedha (center 90°)
const int stepDelay = 15;  // Smooth movement ke liye speed delay

void setup() {
  sg90.attach(servoPin);
  pinMode(ldr1Pin, INPUT);
  pinMode(ldr2Pin, INPUT);
  pinMode(ledPin, OUTPUT);

  sg90.write(pos);         // Power on hote hi panel center mein aaye
  Serial.begin(9600);      // Serial Monitor par voltage dekhne ke liye
  delay(1000);
}

void loop() {
  // 1. Dono LDR Sensors se Light Read Karein
  // Note: 3-pin digital LDR modules light par LOW (0) signal dete hain
  int leftLight  = digitalRead(ldr1Pin);
  int rightLight = digitalRead(ldr2Pin);

  // 2. Solar Tracking Logic (East-West Movement)
  if (leftLight == LOW && rightLight == HIGH) {
    if (pos < 180) {
      pos++;
      sg90.write(pos);
      delay(stepDelay);
    }
  } 
  else if (rightLight == LOW && leftLight == HIGH) {
    if (pos > 0) {
      pos--;
      sg90.write(pos);
      delay(stepDelay);
    }
  }

  // 3. Original Solar Plate Voltage Reading & LED Logic
  int rawValue = analogRead(solarPin);
  float voltage = rawValue * (5.0 / 1023.0);

  if (voltage >= 1.5) {
    digitalWrite(ledPin, HIGH);  // Roshni detect hui -> LED ON
  } else {
    digitalWrite(ledPin, LOW);   // Roshni nahi -> LED OFF
  }

  // 4. Serial Monitor Output (Viva Demo Ke Liye)
  Serial.print("Angle: ");
  Serial.print(pos);
  Serial.print("°  |  Solar Voltage: ");
  Serial.print(voltage, 2);
  Serial.println(" V");

  delay(50);
}
