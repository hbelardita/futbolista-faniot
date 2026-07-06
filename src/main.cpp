#ifndef UNIT_TEST

#include <Arduino.h>
#include <BluetoothSerial.h>
#include "MotorController.h"

// Pin mappings from design.md:
// Left Motor: ENA=32, IN1=33, IN2=25
// Right Motor: ENB=23, IN3=19, IN4=18
MotorController motor(32, 33, 25, 23, 19, 18);
BluetoothSerial SerialBT;

void setup() {
    Serial.begin(115200);
    motor.begin();
    
    if (!SerialBT.begin("FutbolRobot")) {
        Serial.println("An error occurred initializing Bluetooth");
    } else {
        Serial.println("Bluetooth initialized. Device name: FutbolRobot");
    }
}

void loop() {
    if (SerialBT.available()) {
        char cmd = SerialBT.read();
        
        // Handle movement commands
        if (cmd == 'F') {
            motor.forward();
            Serial.println("Command: Forward");
        } else if (cmd == 'B') {
            motor.backward();
            Serial.println("Command: Backward");
        } else if (cmd == 'L') {
            motor.turnLeft();
            Serial.println("Command: Turn Left");
        } else if (cmd == 'R') {
            motor.turnRight();
            Serial.println("Command: Turn Right");
        } else if (cmd == 'S') {
            motor.stop();
            Serial.println("Command: Stop");
        }
        // Handle speed commands: '0' to '9' map to 0% to 90%
        else if (cmd >= '0' && cmd <= '9') {
            uint8_t speed = (cmd - '0') * 10;
            motor.setSpeed(speed);
            Serial.print("Command: Speed ");
            Serial.print(speed);
            Serial.println("%");
        }
        // Handle speed command 'q' maps to 100%
        else if (cmd == 'q') {
            motor.setSpeed(100);
            Serial.println("Command: Speed 100%");
        }
        // Any other characters are rejected as noise (ignored)
    }
}

#endif // UNIT_TEST
