# Arduino Auto-Target Missile Launcher

<p align="center">
  <img src="Schematic_Diagram.jpg" alt="Arduino launcher wiring diagram" width="720">
</p>

<p align="center">
  <strong>A radar-inspired Arduino project for safe target detection, servo control, and automation demonstrations.</strong>
</p>

---

## Project Overview

The Arduino Auto-Target Missile Launcher uses an **HC-SR04 ultrasonic sensor** mounted on a servo to scan a 180-degree area. The Arduino filters distance readings, confirms a detected object, aims a launcher mechanism toward the target, and can activate an output relay.

This project is intended for **education and controlled laboratory demonstrations** involving embedded programming, robotics, sensors, and automation.

> [!CAUTION]
> This is a **projectile launcher**. Use only inert, lightweight test objects and operate the system in a clear, controlled environment. Keep people, animals, and breakable objects away from the launch area. Do not modify the system for dangerous, illegal, or harmful use. The creators are not responsible for misuse.

---

## Key Features

- 180-degree ultrasonic radar-style scan
- Median filtering for more reliable distance readings
- Two-reading target confirmation
- Servo-controlled radar, rotation, and launcher arm
- Active-low relay output for an ignition or actuation module
- Built-in servo self-test
- Serial Monitor output for angle and distance diagnostics
- Configurable dry-run mode for testing without relay activation

---

## Project Team

| Name | Registration |
|---|---|
| Danish Ashfaq | 2024-CS-016 |
| Danyal Qaisar | 2024-CS-032 |
| Mutti ur Rehman | 2024-CS-058 |
| Abid Ali | 2024-CS-064 |
| M. Ahmad | 2024-CS-068 |
| Ameer Hamza | 2024-CS-070 |
| Hamza Anjum | 2024-CS-088 |

---

## Hardware

| Component | Quantity | Purpose |
|---|---:|---|
| Arduino Uno | 1 | Main controller |
| HC-SR04 ultrasonic sensor | 1 | Target distance measurement |
| Standard positional servo motor | 3 | Radar, base rotation, and launcher arm |
| Relay module | 1 | Controls the ignition or actuator output |
| External 5-6 V servo power supply | 1 | Supplies servo motors |
| Ignition or actuation module | 1 | Optional launch mechanism |
| Detection LED | 1 | Target and onboard status indication |
| Jumper wires | - | Electrical connections |
| Launcher chassis and mounting hardware | 1 | Mechanical assembly |

**Servo warning:** Use three **180-degree positional servos**. Continuous-rotation servos cannot hold the required angles. Never power all servos directly from the Arduino 5 V pin or USB.

---

## Wiring

| Arduino pin | Connected device |
|---:|---|
| D2 | HC-SR04 Echo |
| D3 | HC-SR04 Trig |
| D4 | Relay input |
| D9 | Rotary/base servo signal |
| D10 | Arm servo signal |
| D11 | Radar servo signal |
| D13 | Detection/status LED |
| 5 V / GND | Sensor and common circuit power |

<p align="center">
  <img src="Schematic_Diagram.jpg" alt="Complete schematic and wiring diagram" width="720">
</p>

Connect all grounds together: Arduino ground, servo supply ground, sensor ground, relay ground, and chassis ground.

---

## How It Works

1. The program initializes the three servos to their home positions.
2. The optional self-test moves each servo gently.
3. The radar servo scans continuously from 0 degrees to 180 degrees.
4. The HC-SR04 takes several readings at each angle.
5. Outliers are removed using a median filter.
6. An object within 50 cm must be detected twice in succession.
7. The rotary servo aims the launcher toward the radar angle.
8. The arm servo raises the mechanism.
9. The relay activates for 400 ms, when firing is enabled.
10. The system halts after the first confirmed firing cycle.

---

## Arduino Setup

### 1. Prepare the Arduino

1. Install the Arduino IDE.
2. Open `Missile_Launch_Full/Missile_Launch_Full.ino`.
3. Install or verify that the standard `Servo` library is available.
4. Connect the Arduino to the computer with a USB cable.
5. Select the correct **board** and **port** in the Arduino IDE.
6. Upload the sketch.

### 2. Test the Sensor

Open `Ultrasonic_Test/Ultrasonic_Test.ino` before testing the complete launcher. This sketch reports ultrasonic pulse duration and distance in the Serial Monitor.

- Set the Serial Monitor baud rate to **9600**.
- Hold a flat object approximately 10-30 cm in front of the sensor.
- Verify that the Echo pin reports stable distances.

### 3. Run Safely

Before enabling firing:

1. Disconnect the relay or ignition module.
2. Set `FIRE_ENABLED` to `0` in the main sketch.
3. Upload and test servo movement with the launcher arm mechanically restrained or removed.
4. Set `FIRE_ENABLED` to `1` only after all mechanical and electrical checks are complete.

```cpp
#define TARGET_DISTANCE 50
#define TARGET_CONFIRM  2
#define ARM_RAISE       90
#define IGNITION_TIME   400
#define FIRE_ENABLED    1
```

Set `FIRE_ENABLED` to `0` for a dry run. Set `REVERSE_ROTARY` to `1` if the base servo is mounted in a mirrored direction.

---

## Project Files

```text
Surface_to_air_missile_Project/
|-- Missile_Launch_Full/
|   |-- Missile_Launch_Full.ino       # Main radar, servo, and relay program
|-- Ultrasonic_Test/
|   |-- Ultrasonic_Test.ino           # Standalone HC-SR04 diagnostic
|-- Schematic_Diagram.jpg             # Circuit and wiring diagram
|-- project_video.mp4                  # Project demonstration
|-- README.md
```

---

## Demo

<p>
  <a href="project_video.mp4">
    <img src="https://img.shields.io/badge/VIDEO-Watch%20Project%20Demo-red?style=for-the-badge&logo=youtube&logoColor=white" alt="Watch Project Demo">
  </a>
</p>

**[Open or download the project demonstration video](project_video.mp4)**

---

## Adjustable Parameters

| Parameter | Default | Purpose |
|---|---:|---|
| `TARGET_DISTANCE` | 50 cm | Maximum detection distance |
| `TARGET_CONFIRM` | 2 readings | Consecutive detections required to fire |
| `SCAN_STEP` | 3 degrees | Angle moved after each scan |
| `RADAR_SETTLE` | 60 ms | Servo settling time |
| `ARM_RAISE` | 90 degrees | Arm firing position |
| `ARM_TRAVEL_MS` | 900 ms | Time allowed for arm movement |
| `IGNITION_TIME` | 400 ms | Relay activation duration |
| `FIRE_ENABLED` | 1 | Enables or disables relay activation |
| `SELF_TEST` | 1 | Enables or disables the startup servo test |
| `REVERSE_ROTARY` | 0 | Inverts base servo direction |

---

## Safety and Responsible Use

- Do not aim the launcher at people or animals.
- Use only soft, inert objects in a controlled test area.
- Wear appropriate eye protection.
- Secure the assembly against movement or tipping.
- Use a current-limited, fused external servo supply.
- Keep high-voltage or combustion components away from children and untrained users.
- Never leave the project unattended while powered.
- Do not use the device outdoors or near restricted or public areas.

## Disclaimer

This repository is published for educational and software experimentation purposes. The hardware must not be used to harm people, animals, property, or the environment.
