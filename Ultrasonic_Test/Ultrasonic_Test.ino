/*
  HC-SR04 Ultrasonic Sensor Test
  ------------------------------
  Use this to check ONLY the ultrasonic sensor wiring, separate from the launcher.

  Wiring (same as the main sketch):
    HC-SR04 VCC  -> Arduino 5V
    HC-SR04 GND  -> Arduino GND
    HC-SR04 TRIG -> Arduino D3
    HC-SR04 ECHO -> Arduino D2

  Open Serial Monitor at 9600 baud. Hold a flat hand 10-30 cm in front of the
  two "eyes" of the sensor.

  Expected:
    duration: 1200 us | distance: 20.6 cm
  If duration is always 0 -> the Echo signal is not reaching D2 (wiring/power/
  swapped Trig-Echo/dead sensor).
*/

#define TRIG_PIN 3
#define ECHO_PIN 2

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);
  delay(500);
  Serial.println(F("HC-SR04 test: Trig=D3  Echo=D2"));
}

void loop() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(5);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000UL);

  Serial.print(F("duration: "));
  Serial.print(duration);
  Serial.print(F(" us | distance: "));
  if (duration == 0) {
    Serial.println(F("NO ECHO"));
  } else {
    Serial.print(duration * 0.0343 / 2.0);
    Serial.println(F(" cm"));
  }

  delay(300);
}
