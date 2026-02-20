# Arduino Rover (Elegoo Mega 2560 R3) — IR Remote + Future Autonomous Mode

This rover currently supports **manual driving via an IR remote**, and the long-term goal is a dual-mode system:
- **Manual mode:** drive with the remote
- **Autonomous mode:** press the **FUNC** button to toggle a “Roomba-style” behavior (wander + obstacle avoidance)

---

## Hardware

- **Board:** Elegoo Mega 2560 R3 (Arduino Mega 2560 compatible)
- **Motor driver:** TB6612FNG
- **Input:** IR receiver + IR remote
- **Chassis:** 4WD rover platform (4 DC motors)

> Note: At the moment, only the IR receiver/remote is physically connected and tested.  
> The motor control logic is implemented in code and ready to be wired up.

---

## Current Features

- IR remote input (receiver decoding + command mapping)
- Differential drive movement logic:
  - Forward / Reverse
  - Left / Right turns (skid steering)
- Hard brake behavior (instant stop)

---

## Planned Features / Roadmap

### Driving improvements
- Smooth acceleration/deceleration (ramping)
- Speed control (variable PWM instead of fixed speed)
- “Soft brake” vs “hard brake” modes

### Autonomous mode (FUNC button)
- Toggle manual ↔ autonomous
- Basic obstacle avoidance (Roomba-style wandering)
- Sensor integration (likely ultrasonic) + simple reactive behavior
- Later: cleaner state machine + better navigation logic

---

## Project Structure (PlatformIO)

Typical PlatformIO layout:

- `src/` — main application code
- `lib/` — reusable modules (currently unused)
- `include/` — headers
- `platformio.ini` — build configuration

---

## Design Notes

### Why PlatformIO?
PlatformIO keeps the workflow clean and reproducible:
- consistent builds
- library management
- easier multi-file organization than the Arduino IDE

---

## Wiring Notes (TB6612FNG)

TB6612FNG uses:
- **PWMA / PWMB** for speed control (PWM)
- **AIN1/AIN2** for Motor A direction
- **BIN1/BIN2** for Motor B direction
- **STBY** to enable the driver

---

## How to Build / Upload

1. Install VSCode + PlatformIO extension
2. Clone this repo
3. Open the folder in VSCode
4. Select the correct environment in `platformio.ini` (Mega 2560)
5. Build/Upload from PlatformIO:
   - **Build:** checkmark icon
   - **Upload:** right arrow icon

---

## Notes / Status

✅ IR remote input and command parsing works  
🟡 Motor control logic implemented (awaiting wiring + on-robot test)  
🔜 Sensor integration + autonomous mode

---

## License

MIT.