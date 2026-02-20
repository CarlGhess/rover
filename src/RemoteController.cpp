#include "RemoteController.h"
#include <IRremote.h>

/**
 * IR Code Mapping
 * ----------------
 * Button : IR Code
 * Stop       : 28
 * Forward    : 24
 * Backward   : 82
 * Left       : 8
 * Right      : 90
 * SwitchMode : 71
 *
 * These values were observed from the specific remote being used.
 */

RemoteCmd RemoteController::readInput(uint16_t cmd, uint32_t nowMs)
{

    // map raw IR codes to high-level commands
    RemoteCmd out = RemoteCmd::None;
    switch (cmd)
    {
    case 24:
        out = RemoteCmd::Forward;
        break;
    case 90:
        out = RemoteCmd::Right;
        break;
    case 82:
        out = RemoteCmd::Backward;
        break;
    case 8:
        out = RemoteCmd::Left;
        break;
    case 28:
        out = RemoteCmd::Stop;
        break;
    case 71:
        out = RemoteCmd::SwitchMode;
        break;
    default:
        out = RemoteCmd::None;
        break;
    }

    // update timestamp and previous command tracking
    if (out != RemoteCmd::None)
    {
        if (out == _prevCmd)
        {
            // if button is being held:
            // - allow movement commands to repeat
            // - prevent repeated mode toggling
            if (_prevCmd == RemoteCmd::SwitchMode)
            {
                return RemoteCmd::None;
            }
            _prevCmdTime = nowMs;
            return _prevCmd;
        }
        else
        {
            // new command received
            _prevCmdTime = nowMs;
            _prevCmd = out;
        }
    }

    return out;
}