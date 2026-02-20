#include "Motor.h"

Motor::Motor(Pins pins) : _p(pins) {}

void Motor::begin()
{
    // configure direction and PWM pins for both channels
    pinMode(_p.AIN1, OUTPUT);
    pinMode(_p.AIN2, OUTPUT);
    pinMode(_p.PWMA, OUTPUT);
    pinMode(_p.BIN1, OUTPUT);
    pinMode(_p.BIN2, OUTPUT);
    pinMode(_p.PWMB, OUTPUT);

    // TB6612FNG outputs are disabled when STBY is LOW
    // set HIGH to enable the driver before attempting to move
    digitalWrite(_p.STBY, HIGH);

    // start in a safe, stopped state
    coast();
}

void Motor::setSpeed(uint8_t speed)
{
    _speed = speed;
}

void Motor::setLeftForward(uint8_t s)
{
    // TB6612FNG: IN1=HIGH, IN2=LOW => forward
    digitalWrite(_p.AIN1, HIGH);
    digitalWrite(_p.AIN2, LOW);
    analogWrite(_p.PWMA, s);
}

void Motor::setLeftBackward(uint8_t s)
{
    // TB6612FNG: IN1=LOW, IN2=HIGH => backward
    digitalWrite(_p.AIN1, LOW);
    digitalWrite(_p.AIN2, HIGH);
    analogWrite(_p.PWMA, s);
}

void Motor::setRightForward(uint8_t s)
{
    digitalWrite(_p.BIN1, HIGH);
    digitalWrite(_p.BIN2, LOW);
    analogWrite(_p.PWMB, s);
}

void Motor::setRightBackward(uint8_t s)
{
    digitalWrite(_p.BIN1, LOW);
    digitalWrite(_p.BIN2, HIGH);
    analogWrite(_p.PWMB, s);
}

void Motor::coast()
{
    // "coast" stop:
    // - PWM=0 removes drive power
    // - direction pins LOW/LOW puts the H-bridge into a neutral state
    analogWrite(_p.PWMA, 0);
    analogWrite(_p.PWMB, 0);
    digitalWrite(_p.AIN1, LOW);
    digitalWrite(_p.AIN2, LOW);
    digitalWrite(_p.BIN1, LOW);
    digitalWrite(_p.BIN2, LOW);
}

void Motor::brake()
{
    // "short brake" (hard stop):
    // TB6612FNG brakes when both inputs are the same (HIGH/HIGH or LOW/LOW)
    // using HIGH/HIGH and full PWM makes it clamp down hard
    digitalWrite(_p.AIN1, HIGH);
    digitalWrite(_p.AIN2, HIGH);
    digitalWrite(_p.BIN1, HIGH);
    digitalWrite(_p.BIN2, HIGH);
    analogWrite(_p.PWMA, 255);
    analogWrite(_p.PWMB, 255);
}

void Motor::apply(RemoteCmd cmd)
{
    // map remote commands to motor actions
    // differential turning: one side forward, the other backward
    switch (cmd)
    {
    case RemoteCmd::Forward:
        setLeftForward(_speed);
        setRightForward(_speed);
        break;

    case RemoteCmd::Backward:
        setLeftBackward(_speed);
        setRightBackward(_speed);
        break;

    case RemoteCmd::Left:
        setLeftBackward(_speed);
        setRightForward(_speed);
        break;

    case RemoteCmd::Right:
        setLeftForward(_speed);
        setRightBackward(_speed);
        break;

    case RemoteCmd::Stop:
        brake();
        break;

    case RemoteCmd::None:
    case RemoteCmd::SwitchMode: // not implemented yet
    default:
        // do nothing: timeout logic calls coast()
        break;
    }
}