# Tasks: Bluetooth Motor Control

## Review Workload Forecast
* Decision needed before apply: No
* Chained PRs recommended: No
* Chain strategy: size-exception
* 400-line budget risk: Low
* Estimated changed lines: 150-200 lines
* Delivery strategy: ask-on-risk

## Suggested Work Units
* Unit 1: MotorController Class Interface and Core Logic (Phases 1-2)
* Unit 2: Bluetooth Serial Integration and Parsing (Phase 3)
* Unit 3: Verification, Unit Testing, and Cleanup (Phases 4-5)

## Phases

### Phase 1: Foundation
* [x] 1.1 Create the directory structure if not already present.
* [x] 1.2 Create `include/MotorController.h` declaring the `MotorController` class interface, including movement and speed regulation methods, state getters, and private pins.

### Phase 2: Core Motor Controller
* [x] 2.1 Create `src/MotorController.cpp` implementing H-bridge pin initializations and safe GPIO direction/speed state transitions.
* [x] 2.2 Implement the `analogWrite` mapping from speed percentages (0-100%) to 8-bit PWM values (0-255).

### Phase 3: Bluetooth Serial Parser
* [x] 3.1 Modify `src/main.cpp` to include `<BluetoothSerial.h>` and initialize a Classic Bluetooth Serial connection as `"FutbolRobot"`.
* [x] 3.2 Add polling logic to decode received ASCII characters: 'F', 'B', 'L', 'R', 'S' for directions, and '0'-'9', 'q' (100%) for speed, calling the corresponding `MotorController` methods.

### Phase 4: Verification
* [x] 4.1 Create `test/test_main.cpp` using the Unity testing framework.
* [x] 4.2 Write unit tests verifying parser state transitions, command boundaries, and correct speed calculations.

### Phase 5: Documentation & Cleanup
* [x] 5.1 Verify compilation with PlatformIO without warnings.
* [x] 5.2 Validate correct GPIO pin mappings (no input-only pins used).
* [x] 5.3 Remove debug prints and redundant comments.
