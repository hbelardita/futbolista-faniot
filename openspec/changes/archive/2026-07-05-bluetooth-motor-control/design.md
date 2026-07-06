# Technical Design: Bluetooth Motor Control

## Technical Approach
1. **MotorController C++ Class**: Encapsulates direction and speed control of the L298N dual H-bridge motor driver. GPIO pins are configurable via the constructor for board flexibility. We use ESP32's `analogWrite()` (part of the modern ESP32 Arduino core, mapping internally to the LEDC PWM hardware) to drive the enable pins (`ENA` and `ENB`) for speed control.
2. **Bluetooth Communication**: Utilizes the standard `BluetoothSerial.h` library to establish a Classic Bluetooth Serial link. The system initializes the Bluetooth module with the device name `"FutbolRobot"`.
3. **Control Loop**: In `src/main.cpp`, the main loop continuously polls `SerialBT.available()`. Characters are read, validated against specifications, and dispatched to `MotorController` methods.

## Architecture Decisions
* **Configurable GPIO Pins**: Standard constructor injection allows specifying control pins for both motors.
  * **Input-Only Pins Restriction**: GPIO34, GPIO35, and GPIO36 are input-only (GPI) pins on the ESP32. They lack output drivers and cannot be used as outputs to drive the L298N control or enable lines.
  * **Default Pinout Mapping**: Safe general-purpose output pins from the bottom header are selected to avoid conflict with input-only pins:
    * **Left Motor**: `ENA = 32` (PWM speed control), `IN1 = 33`, `IN2 = 25` (Direction control)
    * **Right Motor**: `ENB = 23` (PWM speed control), `IN3 = 19`, `IN4 = 18` (Direction control)
* **ESP32 PWM Speed Control**: The system leverages `analogWrite()` on ENA and ENB. Received speed levels are mapped linearly from percent (0-100%) to an 8-bit duty cycle (0-255).
* **Safe GPIO State Transitions**: To prevent transient driver issues or shoot-through currents, directional pins (`IN1`-`IN4`) are set to their target states prior to ramping the PWM speed on `ENA`/`ENB`.

## Data Flow
The sequence below outlines the command ingestion flow:
```mermaid
sequenceDiagram
    participant UserApp as Bluetooth RC App
    participant Main as main.cpp (SerialBT)
    participant Motor as MotorController
    participant L298N as L298N Driver / GPIOs

    UserApp->>Main: Send 'F' (Direction) or '5' (Speed)
    alt Character is Valid Direction ('F', 'B', 'L', 'R', 'S')
        Main->>Motor: forward(), backward(), turnLeft(), turnRight(), or stop()
        Motor->>L298N: Set direction GPIO pins
        Motor->>L298N: Apply PWM duty cycle (analogWrite)
    else Character is Valid Speed ('0'-'9', 'q')
        Main->>Motor: setSpeed(percent)
        Motor->>L298N: Update ENA/ENB PWM duty cycle
    else Character is Invalid (Noise)
        Main->>Main: Ignore character, no state changes
    end
```

## File Changes
* **[include/MotorController.h](file:///home/horacio/Documents/tmp/futbolista-faniot/include/MotorController.h)**: Declaration of the `MotorController` class interface.
* **[src/MotorController.cpp](file:///home/horacio/Documents/tmp/futbolista-faniot/src/MotorController.cpp)**: Implementation of motor driving methods and LEDC/analogWrite speed mapping.
* **[src/main.cpp](file:///home/horacio/Documents/tmp/futbolista-faniot/src/main.cpp)**: Entry point. Initializes Bluetooth, registers control loops, handles ASCII parsing and routing.

## Interfaces / Contracts

### MotorController C++ Header (`include/MotorController.h`)
```cpp
#pragma once
#include <Arduino.h>

class MotorController {
public:
    // Configurable pin constructor
    MotorController(uint8_t ena, uint8_t in1, uint8_t in2, 
                    uint8_t enb, uint8_t in3, uint8_t in4);

    // Configures GPIO pin modes
    void begin();

    // Movement Commands
    void forward();
    void backward();
    void turnLeft();
    void turnRight();
    void stop();

    // Speed Regulation (0 - 100%)
    void setSpeed(uint8_t speedPercent);

    // Getters for status monitoring/testing
    uint8_t getSpeed() const { return _speedPercent; }
    char getDirection() const { return _currentDir; }

private:
    uint8_t _ena, _in1, _in2;
    uint8_t _enb, _in3, _in4;
    uint8_t _speedPercent;
    char _currentDir; // 'F', 'B', 'L', 'R', 'S'

    void applyMovement(uint8_t in1Val, uint8_t in2Val, 
                       uint8_t in3Val, uint8_t in4Val, char dir);
};
```

## Testing Strategy
* **Hardware-Independent Unit Testing**: We will implement a unit test in the `test/` directory using PlatformIO Unity framework. By mock-defining or conditionally compiling `Arduino.h` functions (such as `digitalWrite` and `analogWrite`), we can feed characters to the command parsing logic and assert that the internal variables (like `getSpeed()` or `getDirection()`) update correctly.
* **Logging/Diagnostics**: The code will include debug messages compiled conditionally (`#ifdef DEBUG`) that log GPIO updates to the hardware Serial port, enabling hardware-free monitoring of output states.

## Migration / Rollout
* **Rollout**: Implement the files, compile via PlatformIO, upload to the target ESP32 robot, and pair with the mobile controller.
* **Rollback**: Delete `include/MotorController.h` and `src/MotorController.cpp`, and revert modifications on `src/main.cpp` using `git checkout`.

## Open Questions
* **Power Source brownouts**: Will the battery supply drop below critical levels during high-acceleration spikes? If so, soft-start ramps may need to be integrated into `setSpeed`.
