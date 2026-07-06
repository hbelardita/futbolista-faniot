#pragma once

#ifndef UNIT_TEST
#include <Arduino.h>
#else
#include <stdint.h>
#define OUTPUT 0x03
#define HIGH 0x1
#define LOW 0x0
void pinMode(uint8_t pin, uint8_t mode);
void digitalWrite(uint8_t pin, uint8_t val);
void analogWrite(uint8_t pin, int val);
#endif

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
