# Proposal: Bluetooth Motor Control

## Intent
Control the Faniot ESP32 soccer robot via Bluetooth Serial using the "Bluetooth RC Controller" mobile app. The robot uses an L298N motor driver and two motor-reducers to drive.

## Scope

### In Scope
1. Initialize ESP32 Bluetooth Serial receiver.
2. Parse incoming ASCII commands ('F' Forward, 'B' Backward, 'L' Left, 'R' Right, 'S' Stop) in the main loop.
3. Implement `MotorController` C++ class for L298N driver using GPIO direction and PWM/Enable control.
4. Speed control decoding (characters '0'-'9', and 'q') and adjusting motor PWM duty cycles accordingly.

### Out of Scope
1. Processing other commands (e.g., lights, horn).

## Capabilities

### New Capabilities
- `motor-control`: C++ API/class to drive motors.
- `bluetooth-control`: Bluetooth receiver and input parser.

### Modified Capabilities
- None.

## Approach
- Create `MotorController` class to encapsulate L298N pin configuration (direction and enable pins) and movement logic. It will expose a setSpeed(uint8_t speed) method (or direct speed arguments) and apply PWM signals to the L298N enable pins (ENA, ENB) using ESP32 PWM capabilities.
- Integrate the Arduino `BluetoothSerial.h` library to establish a Classic Bluetooth Serial link.
- In the main loop, check for available Bluetooth data, read ASCII characters, and map them to `MotorController` calls.

## Affected Areas
- `src/main.cpp`: Main setup and loop routines.
- `include/MotorController.h` / `src/MotorController.cpp`: New motor driver class.
- `platformio.ini`: Configuration check.

## Risks
- Bluetooth connection drops or latency.
- Incorrect GPIO pin mapping causing motor damage or reverse behavior.
- High current draw from motors causing ESP32 brownouts.

## Rollback Plan
Revert additions (delete `MotorController.h`, `MotorController.cpp`) and restore `src/main.cpp` and `platformio.ini` using `git checkout`.

## Dependencies
- `BluetoothSerial` Arduino library.
- ESP32 Arduino framework.

## Success Criteria
- ESP32 compiles successfully and can pair with the app.
- Receiving 'F', 'B', 'L', 'R', or 'S' over Bluetooth Serial correctly triggers the corresponding motor states.
- GPIO direction and enable pins change states accordingly.
- Sending speed commands ('0'-'9', 'q') over Bluetooth Serial updates the PWM duty cycle on the ENA and ENB pins.
