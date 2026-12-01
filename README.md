# ESP32 Bluetooth-Controlled 4WD Robot

A wireless four-wheel-drive robotic car built using ESP32, BTS7960 motor drivers, and four DC geared motors. The robot is controlled remotely through a smartphone using Bluetooth communication.

## Project Overview

This project demonstrates wireless robotic vehicle control using an ESP32 microcontroller. Bluetooth commands are received from a smartphone and processed to control the direction and movement of four DC motors.

Two BTS7960 motor driver modules independently control the left and right motor groups, enabling forward, backward, left, right, and stop movements.

## Features

- Wireless Bluetooth control
- Four-wheel-drive mechanism
- Forward and reverse movement
- Left and right turning
- Independent left/right motor control
- High-current motor driver interface
- Smartphone-based operation

## Hardware Components

| Component | Quantity |
|---|---:|
| ESP32 DevKit | 1 |
| BTS7960 Motor Driver | 2 |
| DC Geared Motors | 4 |
| Robot Chassis | 1 |
| Wheels | 4 |
| Battery | 1 |
| Connecting Wires | As required |

## Pin Configuration

| ESP32 GPIO | Motor Driver |
|---|---|
| GPIO 25 | Left RPWM |
| GPIO 26 | Left LPWM |
| GPIO 27 | Left R_EN |
| GPIO 14 | Left L_EN |
| GPIO 32 | Right RPWM |
| GPIO 33 | Right LPWM |
| GPIO 18 | Right R_EN |
| GPIO 19 | Right L_EN |

Both drivers share ESP32 ground and regulated 5V logic supply.

## Circuit Diagram

Add the wiring diagram here:

![Circuit Diagram](circuit/circuit-diagram.png)
<img width="2212" height="1445" alt="blutooth_crkt_robo" src="https://github.com/user-attachments/assets/8441a9e3-0240-4af7-b672-2a3647cf5b73" />


## Bluetooth Commands

| Command | Function |
|---|---|
| F | Forward |
| B | Backward |
| L | Left |
| R | Right |
| S | Stop |

## Working Principle

1. The smartphone establishes a Bluetooth connection with the ESP32.
2. The user sends a movement command.
3. ESP32 receives and processes the command.
4. The motor drivers control the left and right motor groups.
5. The robot moves according to the selected command.

## Software Requirements

- Arduino IDE
- ESP32 Arduino Board Package
- Bluetooth terminal or compatible robot controller application

## Installation

1. Install Arduino IDE.
2. Install the ESP32 board package.
3. Open `code/bluetooth_4wd_robot.ino`.
4. Select the correct ESP32 board and COM port.
5. Upload the firmware.
6. Pair your smartphone with the robot.
7. Send movement commands.

## Safety

- Verify battery voltage against motor and driver ratings.
- Check combined motor stall current for each driver.
- Use a correctly rated fuse.
- Keep all grounds common.
- Test with wheels lifted before ground operation.
- Stop the robot if Bluetooth communication is lost.

## Future Improvements

- PWM speed control
- Servo-based steering
- Obstacle avoidance
- ESP32-CAM integration
- Autonomous navigation
- Mobile application interface

## Technologies

`ESP32` `Bluetooth` `Arduino IDE` `C++` `BTS7960` `DC Motors` `Embedded Systems` `Robotics`

## Author

**Sarthak Kumar Behera**

GitHub: [@sarthakbehera2007](https://github.com/sarthakbehera2007)

---

