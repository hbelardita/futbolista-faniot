#include "MotorController.h"

MotorController::MotorController(uint8_t ena, uint8_t in1, uint8_t in2, 
                                 uint8_t enb, uint8_t in3, uint8_t in4)
    : _ena(ena), _in1(in1), _in2(in2),
      _enb(enb), _in3(in3), _in4(in4),
      _speedPercent(0), _currentDir('S') {}

void MotorController::begin() {
    pinMode(_ena, OUTPUT);
    pinMode(_in1, OUTPUT);
    pinMode(_in2, OUTPUT);
    pinMode(_enb, OUTPUT);
    pinMode(_in3, OUTPUT);
    pinMode(_in4, OUTPUT);
    stop(); // Initial state is stopped
}

void MotorController::forward() {
    applyMovement(HIGH, LOW, HIGH, LOW, 'F');
}

void MotorController::backward() {
    applyMovement(LOW, HIGH, LOW, HIGH, 'B');
}

void MotorController::turnLeft() {
    applyMovement(LOW, HIGH, HIGH, LOW, 'L');
}

void MotorController::turnRight() {
    applyMovement(HIGH, LOW, LOW, HIGH, 'R');
}

void MotorController::stop() {
    applyMovement(LOW, LOW, LOW, LOW, 'S');
}

void MotorController::setSpeed(uint8_t speedPercent) {
    if (speedPercent > 100) speedPercent = 100;
    _speedPercent = speedPercent;
    
    if (_currentDir != 'S') {
        uint8_t pwmVal = (uint16_t)_speedPercent * 255 / 100;
        analogWrite(_ena, pwmVal);
        analogWrite(_enb, pwmVal);
    }
#if defined(DEBUG_MOTOR) && !defined(UNIT_TEST)
    Serial.print("[DEBUG] Speed set to: ");
    Serial.print(_speedPercent);
    Serial.println("%");
#endif
}

void MotorController::applyMovement(uint8_t in1Val, uint8_t in2Val, 
                                   uint8_t in3Val, uint8_t in4Val, char dir) {
    _currentDir = dir;
    
    // Set direction pins first (Safe Transition Logic)
    digitalWrite(_in1, in1Val);
    digitalWrite(_in2, in2Val);
    digitalWrite(_in3, in3Val);
    digitalWrite(_in4, in4Val);
    
    // Then write ENA / ENB PWM values
    uint8_t pwmVal = 0;
    if (dir != 'S') {
        pwmVal = (uint16_t)_speedPercent * 255 / 100;
    }
    analogWrite(_ena, pwmVal);
    analogWrite(_enb, pwmVal);

#if defined(DEBUG_MOTOR) && !defined(UNIT_TEST)
    Serial.print("[DEBUG] Motor action: ");
    Serial.print(dir);
    Serial.print(" | PWM: ");
    Serial.print(pwmVal);
    Serial.print(" | Pins IN1-4: ");
    Serial.print(in1Val);
    Serial.print(in2Val);
    Serial.print(in3Val);
    Serial.println(in4Val);
#endif
}

