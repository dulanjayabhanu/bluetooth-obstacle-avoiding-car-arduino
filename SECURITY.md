# Security Policy

## Scope

This project is an Arduino sketch and documentation for a hobby robot car. It has no server, user accounts, or stored data. The relevant areas are:

- The Arduino sketch (`code/obstacle_car/obstacle_car.ino`)
- The Bluetooth connection between the phone and the HC-05 module
- Hardware safety (battery wiring, power connections)

## Bluetooth Notice

The HC-05 module is usually paired with a default code (such as `1234` or `0000`) and the sketch does not authenticate commands. Anyone within Bluetooth range who pairs with the module can control the car. This project is intended for learning and hobby use, not for security-sensitive applications. You can change the module's name and pairing code using its AT command mode.

## Reporting a Vulnerability or Safety Issue

If you find a security or safety problem, such as an unsafe wiring recommendation in the documentation or a flaw that could cause the car to behave dangerously, please report it privately instead of opening a public issue.

- Use GitHub's **Report a vulnerability** option under the repository's **Security** tab, or
- Email the maintainer at: dulanjayawebs@gmail.com

Please include a description of the problem, the steps to reproduce it, and the hardware you used. You can expect an acknowledgment within a reasonable time, and the issue will be fixed or documented as soon as possible.

## Supported Versions

Only the latest version on the `main` branch is maintained.