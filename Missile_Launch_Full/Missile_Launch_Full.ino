/*
  Arduino Auto Target Missile Launcher
  -------------------------------------
  Fixed version.

  What was wrong in the old sketch
  --------------------------------
  1. TRIG / ECHO pins were swapped (TRIG was 4, ECHO was 3).
     The schematic wires:  TRIG = pin 3, ECHO = pin 2, RELAY = pin 4.
     Pin 4 was being pulsed as a trigger, so the relay got the pulse
     and the ultrasonic sensor was never triggered -> always "No echo".
  2. The relay / ignition pin was never defined or used.
  3. The arm and rotary servos were only written once in setup() and
     never moved again. There was no target -> aim -> raise -> fire logic.

  Hardware you MUST have right before this works
  ----------------------------------------------
  * All 3 servos must be 180 degree (positional) servos, NOT 360 degree
    continuous-rotation servos. A 360 servo will just spin forever.
  * Power the servos from a separate 5-6V supply (2-3A) with a common
    GND to the Arduino. Do not run 3 servos from the Arduino 5V pin/USB.
  * Wiring: Radar=11, Arm=10, Rotary=9, Trig=3, Echo=2, Relay=4, LED=13.
*/

#include <Servo.h>

// ---------------- PIN DEFINITIONS ----------------
#define RADAR_PIN       11
#define ARM_PIN         10
#define ROTARY_PIN      9

#define TRIG_PIN        3      // HC-SR04 Trig  (was 4 - wrong)
#define ECHO_PIN        2      // HC-SR04 Echo  (was 3 - wrong)
#define RELAY_PIN       4      // Ignition relay input
#define DETECTION_LED   13

// ---------------- SETTINGS ----------------
#define TARGET_DISTANCE 50     // cm
#define TARGET_CONFIRM  2      // consecutive detections required

#define RADAR_MIN       0
#define RADAR_MAX       180
#define SCAN_STEP       3
#define RADAR_SETTLE    60     // ms to let radar servo settle

#define ROTARY_INITIAL  90     // launcher base straight ahead
#define ARM_INITIAL     0      // launcher arm resting (down)
#define ARM_RAISE       90     // launcher arm firing (up)  <- adjust if needed
#define ARM_TRAVEL_MS   900    // ms for arm to reach firing position

#define RELAY_ON        LOW    // most relay modules are active-LOW
#define IGNITION_TIME   400    // ms relay stays ON
#define FIRE_ENABLED    1      // set to 0 for a dry run (relay never fires)

#define SELF_TEST       1      // 1 = gentle servo test at power-up
#define REVERSE_ROTARY  0      // 0 = base turns same way as radar servo
                               // 1 = base is mounted mirrored

Servo radarServo;
Servo armServo;
Servo rotaryServo;

int radarAngle = 90;
int direction = 1;
int confirmCount = 0;

// ---------------- ULTRASONIC SENSOR (median filter) ---

float readDistance() {

  float readings[3];
  int valid = 0;

  for (int i = 0; i < 3; i++) {

    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(5);

    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);

    digitalWrite(TRIG_PIN, LOW);

    unsigned long duration = pulseIn(ECHO_PIN, HIGH, 25000UL);

    if (duration > 0) {

      float distance = duration * 0.0343 / 2.0;

      if (distance >= 2.0 && distance <= 400.0) {
        readings[valid] = distance;
        valid++;
      }
    }

    delay(5);
  }

  if (valid == 0) return -1;
  if (valid == 1) return readings[0];
  if (valid == 2) return (readings[0] + readings[1]) / 2.0;

  // median of 3 : rejects a single noisy echo
  if (readings[0] > readings[1]) { float t = readings[0]; readings[0] = readings[1]; readings[1] = t; }
  if (readings[1] > readings[2]) { float t = readings[1]; readings[1] = readings[2]; readings[2] = t; }
  if (readings[0] > readings[1]) { float t = readings[0]; readings[0] = readings[1]; readings[1] = t; }

  return readings[1];
}

// ---------------- TARGET -> AIM -> RAISE -> FIRE ----------------

void fireAt(int targetRadarAngle) {

  int rotaryTarget = REVERSE_ROTARY ? (180 - targetRadarAngle) : targetRadarAngle;
  rotaryTarget = constrain(rotaryTarget, 0, 180);

  digitalWrite(DETECTION_LED, HIGH);

  Serial.print(F("TARGET LOCKED at radar "));
  Serial.print(targetRadarAngle);
  Serial.print(F(" deg -> rotary "));
  Serial.println(rotaryTarget);

  // 1. rotate launcher base toward the target
  rotaryServo.write(rotaryTarget);
  delay(600);

  // 2. raise the launcher arm
  armServo.write(ARM_RAISE);
  delay(ARM_TRAVEL_MS);

  // 3. ignition pulse
  if (FIRE_ENABLED) {
    Serial.println(F("IGNITION ON"));
    digitalWrite(RELAY_PIN, RELAY_ON);
    delay(IGNITION_TIME);
    digitalWrite(RELAY_PIN, !RELAY_ON);
    Serial.println(F("IGNITION OFF"));
  } else {
    Serial.println(F("FIRE DISABLED (dry run)"));
  }

  Serial.println(F("Mission complete. Halting."));

  // 4. stop after firing (one shot), servos stay attached to hold position
  while (true) {
    delay(1000);
  }
}

// ---------------- POWER-UP SERVO SELF TEST ----------------

void selfTest() {

  Serial.println(F("Self test: RADAR servo (pin 11)"));
  for (int a = 90; a <= 180; a += 3) { radarServo.write(a); delay(15); }
  for (int a = 180; a >= 0; a -= 3) { radarServo.write(a); delay(15); }
  for (int a = 0; a <= 90; a += 3)  { radarServo.write(a); delay(15); }

  Serial.println(F("Self test: ROTARY servo (pin 9)"));
  for (int a = ROTARY_INITIAL; a <= ROTARY_INITIAL + 30; a++) { rotaryServo.write(a); delay(15); }
  for (int a = ROTARY_INITIAL + 30; a >= ROTARY_INITIAL - 30; a--) { rotaryServo.write(a); delay(15); }
  for (int a = ROTARY_INITIAL - 30; a <= ROTARY_INITIAL; a++) { rotaryServo.write(a); delay(15); }

  Serial.println(F("Self test: ARM servo (pin 10)"));
  for (int a = ARM_INITIAL; a <= ARM_INITIAL + 30; a++) { armServo.write(a); delay(15); }
  for (int a = ARM_INITIAL + 30; a >= ARM_INITIAL; a--) { armServo.write(a); delay(15); }

  radarServo.write(90);
  Serial.println(F("Self test done"));
  delay(400);
}

// ---------------- SETUP ----------------

void setup() {

  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(DETECTION_LED, OUTPUT);

  digitalWrite(RELAY_PIN, !RELAY_ON);   // make sure relay is OFF at boot
  digitalWrite(DETECTION_LED, LOW);

  radarServo.attach(RADAR_PIN);
  armServo.attach(ARM_PIN);
  rotaryServo.attach(ROTARY_PIN);

  radarServo.write(90);
  armServo.write(ARM_INITIAL);
  rotaryServo.write(ROTARY_INITIAL);

  delay(1000);

  Serial.println(F("Three Servo Radar Demonstration (fixed)"));
  Serial.println(F("Radar=11  Arm=10  Rotary=9  Trig=3  Echo=2  Relay=4"));

#if SELF_TEST
  selfTest();
#endif

  radarAngle = 90;
  direction = 1;
  confirmCount = 0;
}

// ---------------- LOOP ----------------

void loop() {

  radarServo.write(radarAngle);
  delay(RADAR_SETTLE);

  float distance = readDistance();

  Serial.print(F("Radar angle: "));
  Serial.print(radarAngle);
  Serial.print(F(" | Distance: "));

  if (distance < 0) {

    Serial.println(F("No echo"));
    digitalWrite(DETECTION_LED, LOW);
    confirmCount = 0;

  } else {

    Serial.print(distance);
    Serial.println(F(" cm"));

    if (distance <= TARGET_DISTANCE) {

      digitalWrite(DETECTION_LED, HIGH);
      confirmCount++;

      if (confirmCount >= TARGET_CONFIRM) {
        fireAt(radarAngle);          // does not return
      }

    } else {

      digitalWrite(DETECTION_LED, LOW);
      confirmCount = 0;
    }
  }

  // Continuous radar scanning 0..180

  radarAngle += SCAN_STEP * direction;

  if (radarAngle >= RADAR_MAX) {
    radarAngle = RADAR_MAX;
    direction = -1;
  }

  if (radarAngle <= RADAR_MIN) {
    radarAngle = RADAR_MIN;
    direction = 1;
  }
}
