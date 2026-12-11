# Bluetooth Obstacle Avoiding Car (Arduino UNO)

![Obstacle Car Wall](docs/images/obstacle_car_blueprint_wall.webp)

A Bluetooth-controlled two-wheel robot car built on the Arduino UNO. The car is driven from a smartphone app and uses an ultrasonic sensor mounted on a servo to check for obstacles before it moves forward or turns.

The project is designed as a clean, modular, and easily extendable foundation. All pins, timings, speeds, and angles are defined in one place, and every behavior is a small, single-purpose function. This makes it suitable for students and hobbyists who want to build the car, understand the code, and add their own features.

## Table of Contents

- [Features](#features)
- [Why Use This Project](#why-use-this-project)
- [System Overview](#system-overview)
- [Components](#components)
- [Pin Mapping](#pin-mapping)
- [Bluetooth Controller App](#bluetooth-controller-app)
- [Getting Started](#getting-started)
- [Configuration](#configuration)
- [Code Structure](#code-structure)
- [Simulation](#simulation)
- [Known Limitations](#known-limitations)
- [Ideas for Extension](#ideas-for-extension)
- [License](#license)

## Features

- Manual control over Bluetooth using a smartphone app (forward, backward, left, right).
- Obstacle check before moving forward.
- Side obstacle check before turning: the ultrasonic sensor rotates toward the turning direction, checks the path, then returns to the center.
- Smooth servo movement in 1-degree steps.
- Independent run durations for forward, backward, left, and right movement.
- Independent speed settings for the left and right motors.
- Editable circuit design and simulation file for Cirkit Designer.

## Why Use This Project

- **Readable code.** Variables and functions use meaningful names, and the code is commented, so beginners can follow it without prior experience.
- **No hard-coded values.** Pin numbers, motor speeds, durations, servo angles, and command characters are declared as named constants at the top of the sketch. Rewiring or tuning the car means editing one section.
- **Small, reusable functions.** Movement is split into `turnMotorForward()`, `turnMotorBackward()`, `turnMotorRight()`, `turnMotorLeft()`, and `stopMotor()`. These can be combined to create new behaviors.
- **Reusable obstacle detection.** `isObstacleFound()` returns a simple true or false result and can be used in any new behavior.
- **Gentle servo control.** `rotateServo(int targetAngle)` moves the servo one degree at a time for smoother, more controlled sensor sweeping.
- **Extendable command handling.** Bluetooth commands are processed with a `switch` statement and named constants. Adding a new command requires one new constant and one new case.
- **Safe, precise reversing.** The ultrasonic sensor faces forward and cannot see behind the car, so backward movement uses a short run duration. Each button press moves the car a small distance, which gives the operator fine control.

## System Overview

The diagram below shows the complete circuit and wiring. The image below is a compressed preview. For the full-resolution version with readable pin labels, open the [original circuit diagram (PNG, about 1 MB)](docs/images/circuit_diagram.png).

![Circuit diagram](docs/images/circuit_diagram.webp)

## Components

| Component | Quantity |
|---|---|
| Arduino UNO R3 | 1 |
| Half-size breadboard | 1 |
| L298N motor driver module | 1 |
| DC gear motor (3-6V) | 2 |
| SG90 micro servo | 1 |
| HC-SR04 ultrasonic sensor | 1 |
| HC-05 Bluetooth module | 1 |
| 18650 Li-ion battery | 2 |
| Battery holder (2 cells) | 1 |
| 2-wheel car kit (chassis, 2 wheels, screws, etc.) | 1 |
| Jumper wires | As required |

## Pin Mapping

The pin numbers below match the constants defined at the top of the sketch and the circuit diagram.

| Component | Signal | Arduino Pin |
|---|---|---|
| SG90 servo | Signal | D5 |
| L298N | IN1 (Motor A, left) | D13 |
| L298N | IN2 (Motor A, left) | D12 |
| L298N | ENA (Motor A speed, PWM) | D11 |
| L298N | IN3 (Motor B, right) | D8 |
| L298N | IN4 (Motor B, right) | D7 |
| L298N | ENB (Motor B speed, PWM) | D6 |
| HC-05 | TXD (to Arduino RX) | D2 |
| HC-05 | RXD (from Arduino TX) | D3 |
| HC-SR04 | Trig | D9 |
| HC-SR04 | Echo | D10 |

Refer to the circuit diagram above for the power connections and the common ground between the modules.

## Bluetooth Controller App

The project was tested with the Android app [Arduino Bluetooth Control](https://play.google.com/store/apps/details?id=com.broxcode.arduinobluetoothfree&hl=en). Any Bluetooth serial controller app that can send a single character per button press should also work, as long as the characters match the values in the sketch.

<img src="docs/images/app_controller_ui.webp" alt="Arduino Bluetooth Control app interface with four arrow buttons for forward, right, backward, and left" width="270" height="600">

### Command Characters

Each arrow button must be configured to send the character below.

| Button | Character | Action |
|---|---|---|
| Up | `1` | Move forward |
| Right | `2` | Turn right |
| Down | `3` | Move backward |
| Left | `4` | Turn left |

The following image shows how to change the character sent by each button in the app.

<img src="docs/images/app_button_char_settings.webp" alt="Arduino Bluetooth Control app settings screen showing how to change the character sent by each button" width="270" height="600">

If you use different characters, update the `MOTOR_FORWARD`, `MOTOR_BACKWARD`, `MOTOR_RIGHT`, and `MOTOR_LEFT` constants in the sketch.

## Getting Started

### 1. Build the hardware

Assemble the chassis and wire the components according to the circuit diagram and pin mapping table.

### 2. Install the required libraries

Open the Arduino IDE and install the following through **Sketch > Include Library > Manage Libraries**:

| Library | Source |
|---|---|
| Ultrasonic | Library Manager (third-party) |
| Servo | Included with the Arduino IDE |
| SoftwareSerial | Included with the Arduino IDE |

### 3. Upload the sketch

1. Open `code/obstacle_car/obstacle_car.ino` in the Arduino IDE.
2. Select the board **Arduino Uno** and the correct port.
3. Upload the sketch.

Disconnect the HC-05 TX/RX wires from pins D2 and D3 during upload if the upload fails, then reconnect them afterward.

### 4. Pair the Bluetooth module

1. Power the car.
2. On your phone, pair with the HC-05 module in the Bluetooth settings (the default pairing code is usually `1234` or `0000`).
3. Open the controller app, connect to the HC-05, and confirm the button characters match the table above.

### 5. Drive

Press the arrow buttons to control the car. Open the Serial Monitor at 9600 baud to see status messages.

## Configuration

All settings are declared at the top of `obstacle_car.ino`.

| Setting | Constant | Default |
|---|---|---|
| Left motor speed (0-255) | `motorAspeed` | 200 |
| Right motor speed (0-255) | `motorBspeed` | 200 |
| Forward run duration | `motorForwardDurationInMillis` | 500 ms |
| Backward run duration | `motorBackwardDurationInMillis` | 200 ms |
| Right turn duration | `motorRightDurationInMillis` | 100 ms |
| Left turn duration | `motorLeftDurationInMillis` | 100 ms |
| Safe obstacle distance | `safeRangeInCm` | 15 cm |
| Servo center position | `SERVO_DEFAULT_POSITION` | 90 degrees |
| Servo right scan position | `SERVO_RIGHT_POSITION` | 50 degrees |
| Servo left scan position | `SERVO_LEFT_POSITION` | 130 degrees |
| Servo step delay | `servoRotateDurationInMillis` | 15 ms |
| Bluetooth and USB serial baud rate | `softwareSerialMonitorBaud`, `usbSerialMonitorBaud` | 9600 |

If the car drifts to one side, adjust the two motor speeds independently. If the motors wired in your build spin in the opposite direction, swap the motor wires on the L298N output terminals or swap the HIGH/LOW values in the movement functions.

## Code Structure

| Function | Purpose |
|---|---|
| `setup()` | Initializes the servo, motors, and serial communication |
| `loop()` | Reads Bluetooth commands and runs the matching behavior |
| `turnMotorForward()` | Drives both motors forward for the configured duration, then stops |
| `turnMotorBackward()` | Drives both motors backward for the configured duration, then stops |
| `turnMotorRight()` | Turns the car to the right for the configured duration, then stops |
| `turnMotorLeft()` | Turns the car to the left for the configured duration, then stops |
| `stopMotor()` | Stops both motors |
| `isObstacleFound()` | Returns `true` if an obstacle is closer than `safeRangeInCm` |
| `rotateServo(int targetAngle)` | Moves the servo to the target angle in 1-degree steps |

### Behavior Summary

| Command | Behavior |
|---|---|
| Forward | Checks for an obstacle ahead. Moves forward only if the path is clear. |
| Right | Rotates the sensor to the right, checks for an obstacle, turns right if clear, then returns the sensor to the center. |
| Left | Rotates the sensor to the left, checks for an obstacle, turns left if clear, then returns the sensor to the center. |
| Backward | Moves backward for a short, fixed duration. There is no obstacle check because the sensor faces forward. |

## Simulation

The circuit and code can be opened, edited, and simulated in [Cirkit Designer](https://www.cirkitdesigner.com/) using the file `simulation/obstacle_car.ckt`.

Please note:

- The Cirkit Designer platform does not provide a simulation model for the HC-05 module. It is included in the design as a visual component only, so Bluetooth communication cannot be simulated.
- All other components (motors, motor driver, servo, and ultrasonic sensor) can be simulated.
- The simulation file contains its own copy of the code. The main version is `code/obstacle_car/obstacle_car.ino`. If you change the code, keep both copies in sync.

## Known Limitations

- **Blocking behavior.** The sketch uses `delay()` for motor runs and servo movement. While a command is running, the car does not read new Bluetooth commands. This keeps the code simple for beginners and makes each button press a controlled step.
- **Obstacle check at the start of movement only.** The forward obstacle check happens once before the car moves. If an obstacle appears during the movement, the car will not stop until the run duration ends.
- **No rear detection.** Backward movement is not protected by a sensor. Use caution when reversing.

## Ideas for Extension

- Replace `delay()` with `millis()`-based timing for non-blocking control.
- Add continuous obstacle checking while moving forward.
- Create an autonomous mode that scans left and right and chooses a clear direction.
- Add new commands, such as a spin, a zigzag, or a stop button.
- Add a rear sensor to protect backward movement.
- Add speed control commands from the app.

## License

This project is released under the MIT License. See the [LICENSE](LICENSE) file for details.