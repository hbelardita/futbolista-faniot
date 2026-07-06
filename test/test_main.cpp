#ifdef UNIT_TEST

#include <unity.h>
#include "MotorController.h"

// Mock state tracking
#define MAX_PINS 40
uint8_t mockPinMode[MAX_PINS] = {0};
uint8_t mockDigitalWriteVal[MAX_PINS] = {0};
int mockAnalogWriteVal[MAX_PINS] = {0};

#define MAX_EVENTS 100
struct Event {
    char type; // 'D' for digitalWrite, 'A' for analogWrite
    uint8_t pin;
    int val;
};
Event eventLog[MAX_EVENTS];
int eventCount = 0;

void recordEvent(char type, uint8_t pin, int val) {
    if (eventCount < MAX_EVENTS) {
        eventLog[eventCount++] = {type, pin, val};
    }
}

void pinMode(uint8_t pin, uint8_t mode) {
    if (pin < MAX_PINS) {
        mockPinMode[pin] = mode;
    }
}

void digitalWrite(uint8_t pin, uint8_t val) {
    if (pin < MAX_PINS) {
        mockDigitalWriteVal[pin] = val;
        recordEvent('D', pin, val);
    }
}

void analogWrite(uint8_t pin, int val) {
    if (pin < MAX_PINS) {
        mockAnalogWriteVal[pin] = val;
        recordEvent('A', pin, val);
    }
}

void setUp(void) {
    for (int i = 0; i < MAX_PINS; i++) {
        mockPinMode[i] = 0;
        mockDigitalWriteVal[i] = 0;
        mockAnalogWriteVal[i] = 0;
    }
    eventCount = 0;
}

void tearDown(void) {
    // clean stuff up
}

void test_pin_modes_on_begin(void) {
    MotorController motor(32, 33, 25, 23, 19, 18);
    motor.begin();
    
    TEST_ASSERT_EQUAL(OUTPUT, mockPinMode[32]);
    TEST_ASSERT_EQUAL(OUTPUT, mockPinMode[33]);
    TEST_ASSERT_EQUAL(OUTPUT, mockPinMode[25]);
    TEST_ASSERT_EQUAL(OUTPUT, mockPinMode[23]);
    TEST_ASSERT_EQUAL(OUTPUT, mockPinMode[19]);
    TEST_ASSERT_EQUAL(OUTPUT, mockPinMode[18]);
}

void test_forward_movement(void) {
    MotorController motor(32, 33, 25, 23, 19, 18);
    motor.begin();
    motor.setSpeed(80);
    motor.forward();
    
    TEST_ASSERT_EQUAL('F', motor.getDirection());
    TEST_ASSERT_EQUAL(80, motor.getSpeed());
    
    TEST_ASSERT_EQUAL(HIGH, mockDigitalWriteVal[33]);
    TEST_ASSERT_EQUAL(LOW, mockDigitalWriteVal[25]);
    TEST_ASSERT_EQUAL(HIGH, mockDigitalWriteVal[19]);
    TEST_ASSERT_EQUAL(LOW, mockDigitalWriteVal[18]);
    
    // PWM speed mapping: 80 * 255 / 100 = 204
    TEST_ASSERT_EQUAL(204, mockAnalogWriteVal[32]);
    TEST_ASSERT_EQUAL(204, mockAnalogWriteVal[23]);
}

void test_stop_movement(void) {
    MotorController motor(32, 33, 25, 23, 19, 18);
    motor.begin();
    motor.setSpeed(80);
    motor.forward();
    motor.stop();
    
    TEST_ASSERT_EQUAL('S', motor.getDirection());
    TEST_ASSERT_EQUAL(80, motor.getSpeed());
    
    TEST_ASSERT_EQUAL(LOW, mockDigitalWriteVal[33]);
    TEST_ASSERT_EQUAL(LOW, mockDigitalWriteVal[25]);
    TEST_ASSERT_EQUAL(LOW, mockDigitalWriteVal[19]);
    TEST_ASSERT_EQUAL(LOW, mockDigitalWriteVal[18]);
    
    TEST_ASSERT_EQUAL(0, mockAnalogWriteVal[32]);
    TEST_ASSERT_EQUAL(0, mockAnalogWriteVal[23]);
}

void test_set_speed_while_stopped(void) {
    MotorController motor(32, 33, 25, 23, 19, 18);
    motor.begin();
    motor.stop();
    motor.setSpeed(50);
    
    TEST_ASSERT_EQUAL(50, motor.getSpeed());
    TEST_ASSERT_EQUAL(0, mockAnalogWriteVal[32]);
    TEST_ASSERT_EQUAL(0, mockAnalogWriteVal[23]);
}

void test_safe_transition_logic(void) {
    MotorController motor(32, 33, 25, 23, 19, 18);
    motor.begin();
    motor.setSpeed(80);
    
    eventCount = 0;
    motor.forward();
    
    int firstAnalogWriteIndex = -1;
    int lastDigitalWriteIndex = -1;
    for (int i = 0; i < eventCount; i++) {
        if (eventLog[i].type == 'A') {
            if (firstAnalogWriteIndex == -1) {
                firstAnalogWriteIndex = i;
            }
        } else if (eventLog[i].type == 'D') {
            lastDigitalWriteIndex = i;
        }
    }
    
    TEST_ASSERT_TRUE(firstAnalogWriteIndex != -1);
    TEST_ASSERT_TRUE(lastDigitalWriteIndex != -1);
    TEST_ASSERT_TRUE(lastDigitalWriteIndex < firstAnalogWriteIndex);
}

int main(int argc, char **argv) {
    UNITY_BEGIN();
    RUN_TEST(test_pin_modes_on_begin);
    RUN_TEST(test_forward_movement);
    RUN_TEST(test_stop_movement);
    RUN_TEST(test_set_speed_while_stopped);
    RUN_TEST(test_safe_transition_logic);
    return UNITY_END();
}

#endif // UNIT_TEST
