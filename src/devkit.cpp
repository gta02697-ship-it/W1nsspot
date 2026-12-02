#include <Arduino.h>

const int POT_PIN = 34;
const int MOSFET_PIN = 25;
int lastPwmValue = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n--- W1NSSPOT FAN CONTROLLER ---");
  ledcAttach(MOSFET_PIN, 5000, 8);
  analogReadResolution(12);
}

void loop() {
  int potValue = analogRead(POT_PIN);
  int pwmValue = map(potValue, 0, 4095, 0, 255);
  if (pwmValue < 0) pwmValue = 0;
  if (pwmValue > 255) pwmValue = 255;
  
  if (abs(pwmValue - lastPwmValue) > 2) {
    ledcWrite(MOSFET_PIN, pwmValue);
    lastPwmValue = pwmValue;
    Serial.print("Потенциометр: "); Serial.print(potValue);
    Serial.print(" | ШИМ: "); Serial.println(pwmValue);
  }
  delay(50);
}
