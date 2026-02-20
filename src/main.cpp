#include <Arduino.h>
#include <IRremote.h>
#include "RemoteController.h"
#include "Motor.h"

/**
 * operating modes for the rover
 * - REMOTE_CONTROLLED: IR remote drives the rover
 * - AUTONOMOUS: future obstacle-avoidance mode
 */
enum Mode
{
    REMOTE_CONTROLLED,
    AUTONOMOUS
};

// rover starts in manual mode by default
Mode mode = REMOTE_CONTROLLED;

// --------------------
// remote configuration
// --------------------
const uint8_t IR_PIN = 22;     // IR receiver signal pin
const uint32_t GLIDE_MS = 250; // time (ms) before auto-coast after last command

RemoteController remote;

// motor instance (pins will be provided later once wiring is finalized)
Motor motor;

void setup()
{
    Serial.begin(9600);
    IrReceiver.begin(IR_PIN, true);

    // motor.begin(); // will be enabled once pins are defined/setup
}

void loop()
{

    uint32_t now = millis();

    // -------------------------
    // Handle incoming IR input
    // -------------------------
    if (IrReceiver.decode())
    {
        uint16_t cmd = IrReceiver.decodedIRData.command;
        RemoteCmd rc = remote.readInput(cmd, now);

        if (rc != RemoteCmd::None)
        {
            motor.apply(rc);
        }

        IrReceiver.resume();
    }

    // -----------------------------------------
    // Glide timeout logic
    // If no command received recently,
    // let the rover coast instead of braking.
    // -----------------------------------------
    if (now - remote.prevCmdTime() > GLIDE_MS)
    {
        motor.coast();
    }
}