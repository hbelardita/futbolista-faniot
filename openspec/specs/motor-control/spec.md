# Motor Control Specification

## Purpose
This specification defines the observable behavior of the motor control capability for the soccer robot. It governs how movement commands (direction and speed) are translated into physical GPIO state changes and PWM signals.

## Requirements
1. **Directional Control**: The system MUST support five movement commands: Forward, Backward, Turn Left, Turn Right, and Stop.
2. **Speed Regulation**: The system MUST accept a speed parameter from 0% to 100%.
3. **PWM Duty Cycle Mapping**: The speed parameter SHALL be linearly mapped to the duty cycle of the motor enable PWM outputs (0% speed maps to 0% duty cycle, and 100% speed maps to 100% duty cycle).
4. **GPIO Transition Safety**: During direction changes, the system SHOULD set the direction GPIO outputs before raising the PWM duty cycle to avoid transient driver faults.

## Scenarios

### Scenario 1: Drive Forward at Speed
Given the robot is stopped (0% speed)
When the direction command is set to Forward and speed is set to 80%
Then the left motor direction GPIOs MUST be set to (Pin A: HIGH, Pin B: LOW)
And the right motor direction GPIOs MUST be set to (Pin A: HIGH, Pin B: LOW)
And both PWM enable signals MUST transition to a duty cycle of 80%.

### Scenario 2: Rotate Left in Place
Given the robot is moving Forward at 50% speed
When the direction command is set to Turn Left and speed is set to 60%
Then the left motor direction GPIOs MUST be set to reverse drive (Pin A: LOW, Pin B: HIGH)
And the right motor direction GPIOs MUST be set to forward drive (Pin A: HIGH, Pin B: LOW)
And both PWM enable signals MUST transition to a duty cycle of 60%.

### Scenario 3: Stop Movement
Given the robot is moving Backward at 75% speed
When the direction command is set to Stop
Then both PWM enable signals MUST immediately drop to a duty cycle of 0%
And the left and right motor direction GPIOs MUST be set to LOW.

### Scenario 4: Change Speed While Driving
Given the robot is moving Forward at 40% speed
When the speed is updated to 100%
Then the left and right motor direction GPIOs MUST remain in the forward configuration
And both PWM enable signals MUST transition to a duty cycle of 100%.
