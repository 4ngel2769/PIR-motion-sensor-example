// Pins used:
// (from left to right on the back of the PIR sensor board)
// GND -> GND
// SIG -> GPIO16
// VCC -> 3.3V / 5V

// This code does not require any additional libraries


#include <Arduino.h>

const uint8_t PIR_PIN = 16;
volatile bool motionDetected = false;

void IRAM_ATTR handleMotion() {
  motionDetected = true;
}

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  attachInterrupt(digitalPinToInterrupt(PIR_PIN), handleMotion, RISING);
  Serial.println("PIR warming up...");
  delay(30000); // warmup
  Serial.println("Ready for motion interrupts");
}

void loop() {
  if (motionDetected) {
    Serial.println("Motion detected (interrupt)!");
    // Do something; optionally reset or wait
    motionDetected = false;
  }
  // Other tasks
  delay(50);
}
