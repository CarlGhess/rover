#pragma once
#include <Arduino.h>

/**
 * high-level command abstraction for IR remote input
 * these values are consumed by the Motor class
 */
enum class RemoteCmd
{
    None,
    Forward,
    Backward,
    Left,
    Right,
    Stop,
    SwitchMode // toggles between manual and autonomous modes
};

/**
 * RemoteController
 * ----------------
 * translates raw IR command codes into high-level movement commands
 * also tracks previous command + timestamp for repeat handling
 */
class RemoteController
{
public:
    /**
     * convert a raw IR command into a RemoteCmd
     *
     * @param cmd   raw decoded IR value
     * @param nowMs current time (millis())
     * @return      high-level command (or None if ignored)
     */
    RemoteCmd readInput(uint16_t cmd, uint32_t nowMs);

    /**
     * returns timestamp of last valid command
     * useful for timeout / auto-coast logic
     */
    uint32_t prevCmdTime() const { return _prevCmdTime; }

private:
    RemoteCmd _prevCmd = RemoteCmd::None;   // last valid command received
    uint32_t _prevCmdTime = 0;              // timestamp of last valid command
};