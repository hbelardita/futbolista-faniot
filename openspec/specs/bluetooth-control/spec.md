# Bluetooth Control Specification

## Purpose
This specification defines the input parsing and command dispatching behavior of the Bluetooth interface. It governs how received ASCII characters are mapped to system commands while rejecting invalid noise.

## Requirements
1. **Direction Command Parsing**: The system MUST parse the following ASCII characters as direction commands:
   - 'F' maps to Forward
   - 'B' maps to Backward
   - 'L' maps to Turn Left
   - 'R' maps to Turn Right
   - 'S' maps to Stop
2. **Speed Command Parsing**: The system MUST parse the following ASCII characters as speed commands:
   - '0' through '9' map to speeds from 0% to 90% (in steps of 10%)
   - 'q' maps to 100% speed (maximum speed)
3. **Invalid Input Rejection**: Any ASCII character not specified in the direction or speed command mapping MUST be rejected as noise and MUST NOT trigger any state change or command dispatch.

## Scenarios

### Scenario 1: Dispatch Direction Command
Given the Bluetooth control interface is connected and listening
When the ASCII character 'F' is received over the Bluetooth serial interface
Then the system MUST dispatch a Forward direction command to the motor subsystem.

### Scenario 2: Dispatch Speed Command
Given the Bluetooth control interface is connected and listening
When the ASCII character '5' is received over the Bluetooth serial interface
Then the system MUST dispatch a speed command of 50% to the motor subsystem.

### Scenario 3: Max Speed Request
Given the Bluetooth control interface is connected and listening
When the ASCII character 'q' is received over the Bluetooth serial interface
Then the system MUST dispatch a speed command of 100% to the motor subsystem.

### Scenario 4: Reject Invalid Character Noise
Given the Bluetooth control interface is connected and listening
When an invalid ASCII character (e.g., 'X', 'a', or '\n') is received over the Bluetooth serial interface
Then the system MUST reject the character
And the system MUST NOT dispatch any commands or modify the current direction or speed settings.
