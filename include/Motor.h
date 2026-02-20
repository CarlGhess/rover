#pragma once
#include <Arduino.h>
#include "RemoteController.h"

/**
 * motor
 * -----
 * high-level motor control for a TB6612FNG dual motor driver
 *
 * - left side uses AIN1/AIN2 + PWMA (PWM speed)
 * - right side uses BIN1/BIN2 + PWMB (PWM speed)
 * - STBY must be HIGH to enable the driver outputs
 *
 */
class Motor
{
public:
    /**
     * pin mapping for the TB6612FNG
     * each side has two direction pins + one PWM pin
     */
    struct Pins
    {
        uint8_t AIN1, AIN2, PWMA; // left side
        uint8_t BIN1, BIN2, PWMB; // right side
        uint8_t STBY;             // enable pin
    };

    // constructor only stores the pin mapping
    explicit Motor(Pins pins);

    // configure motor - call once at startup
    void begin();

    /**
     * set default speed used by apply()
     * range: 0-255 (PWM duty cycle)
     */
    void setSpeed(uint8_t speed);

    /**
     * apply a remote command (forward/back/left/right/stop)
     * uses the current default speed (_speed)
     */
    void apply(RemoteCmd cmd);

    /**
     * free-spin stop: sets PWM to 0 and direction pins low
     * the rover will roll to a stop
     */
    void coast();

    /**
     * hard stop: electrically brakes the motors (short brake)
     * this stops quickly but can be abrupt
     */
    void brake();

private:
    Pins _p;
    uint8_t _speed = 200;   // default drive speed

    // helpers for each side/direction. these directly drive TB6612FNG pins
    void setLeftForward(uint8_t s);
    void setRightForward(uint8_t s);
    void setLeftBackward(uint8_t s);
    void setRightBackward(uint8_t s);
};