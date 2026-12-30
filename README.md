# Arduino Auto Target Missile Launcher

---

## Project Overview

This project demonstrates a **DIY Arduino Auto Target Missile Launcher** inspired by radar-based defense systems.
An ultrasonic sensor mounted on a rotating servo scans the surrounding area like a radar system. When an object is detected within the defined distance, the launcher automatically rotates toward the target, raises the launcher arm, and activates the ignition module.

This project is designed for **educational and demonstration purposes** related to Arduino programming, robotics, automation, and sensor systems.

## Main Features

* Ultrasonic radar scanning system
* Automatic target detection
* Servo-controlled launcher rotation
* Servo-controlled launcher elevation
* Ignition activation system
* Distance filtering for stable detection

---

## Hardware Components

* Arduino Uno
* Ultrasonic Sensor (HC-SR04)
* 3x Servo Motors
* Ignition Coil / High Voltage Igniter Module
* Relay Module
* Power Supply
* DIY Launcher Mechanism
* Connecting Wires

---
## System Operation

1. System powers on and moves all servos to their **initial positions**.
2. The radar servo rotates the ultrasonic sensor from **0° to 180°** scanning the environment.
3. Distance readings are filtered to remove noise.
4. If an object is detected within **50 cm**, the system identifies it as a target.
5. The launcher rotates toward the detected direction.
6. The launcher arm moves upward to the firing position.
7. The ignition output activates briefly to launch the projectile.
8. The program stops after firing.

---

## Arduino Code

The complete Arduino program is included in this repository:

```
Missile_Launch_Full.ino
```

This code controls:

* Radar scanning
* Target detection
* Servo movement
* Ignition activation

---

## Wiring Diagram

![Wiring Diagram](Schematic_Diagram.jpg)

---

## Disclaimer

This project is created strictly for **educational and experimental purposes only**.
It should be used responsibly and safely. The creator is not responsible for any misuse of the project.
