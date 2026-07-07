#ifndef UNIT_TEST

#include <Arduino.h>
#include "MotorController.h"

// Pin mappings for Arduino Nano:
// Left Motor: ENA=9, IN1=2, IN2=4
// Right Motor: ENB=10, IN3=7, IN4=8
MotorController motor(9, 2, 4, 10, 7, 8);

void setup() {
    Serial.begin(9600);
    motor.begin();
#ifdef DEBUG_MOTOR
    Serial.println("Init 9600");
#endif
}

void loop() {
    if (Serial.available()) {
        char cmd = Serial.read();
        
        // Handle movement commands
        if (cmd == 'F') {
            motor.forward();
#ifdef DEBUG_MOTOR
            Serial.println("F");
#endif
        } else if (cmd == 'B') {
            motor.backward();
#ifdef DEBUG_MOTOR
            Serial.println("B");
#endif
        } else if (cmd == 'L') {
            motor.turnLeft();
#ifdef DEBUG_MOTOR
            Serial.println("L");
#endif
        } else if (cmd == 'R') {
            motor.turnRight();
#ifdef DEBUG_MOTOR
            Serial.println("R");
#endif
        } else if (cmd == 'S') {
            motor.stop();
#ifdef DEBUG_MOTOR
            Serial.println("S");
#endif
        }
        // Handle speed commands: '0' to '9' map to 0% to 90%
        else if (cmd >= '0' && cmd <= '9') {
            uint8_t speed = (cmd - '0') * 10;
            motor.setSpeed(speed);
#ifdef DEBUG_MOTOR
            Serial.print("V:");
            Serial.println(speed);
#endif
        }
        // Handle speed command 'q' maps to 100%
        else if (cmd == 'q') {
            motor.setSpeed(100);
#ifdef DEBUG_MOTOR
            Serial.println("V:100");
#endif
        }
        // Any other characters are rejected as noise (ignored)
    }
}

#endif // UNIT_TEST
