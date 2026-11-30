# HIRO Real Time

[HIRO Real Time](https://github.com/TakamoriOne/HIRO_RealTime) is an Arduino library for interruptible, real-time movement control on the H.I.R.O. Model TR-01-A robotics platform.

It builds on the [HIRO](https://github.com/TakamoriOne/HIRO) library and adds incremental servo movement, persistent motion phases, and interruptible walking and rotation routines for the Raspberry Pi Pico (`rp2350`) platform.

You can find more info at [Takamori Robot ](https://www.takamorirobot.com)
## Features

- Incremental servo movement with `rtMove`
- Multi-servo movements with `subMovement`
- Repeatable neutral stance setup
- Forward, backward, clockwise, and counterclockwise walking routines
- `MotionNode` state tracking so a motion can resume after each loop
- `LoopCounter` support for counting repeated gait cycles
- Arduino `delay` fallback and FreeRTOS task-delay support

## Requirements

- Arduino IDE or Arduino CLI
- Raspberry Pi Pico / RP2040 board support
- H.I.R.O. Model TR-01-A hardware
- Arduino libraries:
  - `HIRO`
  - `Servo`

> The library declares `rp2040` as its supported architecture.

## Installation

### Arduino Library Manager

1. Install the **HIRO** library.
2. Install **HIRO Real Time**.
3. Select a Raspberry Pi Pico board in the Arduino IDE.

### Manual installation

Clone or download this repository into your Arduino libraries directory:

```text
Documents/Arduino/libraries/
```

The resulting directory should be:

```text
HIRO_RealTime/
```

Restart the Arduino IDE after installation.

## Quick Start

The included [`HIRO_RealTime_Serial`](/C:/Users/josep/Documents/Arduino/libraries/HIRO_RealTime/examples/HIRO_RealTime_Serial/HIRO_RealTime_Serial.ino) example demonstrates interruptible movement from the Serial Monitor on an RP2035:

```cpp
#include <HIRO.h>
#include <HIRO_Motion.h>
#include <HIRO_RealTime.h>
#include <FreeRTOS.h>
#include <task.h>

HIRO hiro;

void hiroMotion(void *param) {
  (void)param;
  int currentCommand = 0;
  MotionNode headNode(0);
  LoopCounter counter(0, &headNode);

  while (true) {
    if (Serial.available() > 1) {
      currentCommand = Serial.parseInt();
      Serial.println(currentCommand);
      counter.reset();
      headNode.setStep(0);
    } else if (counter.getCount() > 3) {
      currentCommand = 0;
      counter.reset();
    }

    switch (currentCommand) {
      case 0:
        neutralStanceRT(hiro);
        break;
      case 1:
        walkForwardRT(hiro, 0, 60, 25, 8, 0, &headNode);
        break;
      case 2:
        walkBackwardRT(hiro, 0, 60, 25, 8, 0, &headNode);
        break;
      case 3:
        rotateCounterClockwiseRT(hiro, 0, 60, 25, 8, &headNode);
        break;
      case 4:
        rotateClockwiseRT(hiro, 0, 60, 25, 8, &headNode);
        break;
      default:
        neutralStanceRT(hiro);
        vTaskDelay(10);
        break;
    }

    counter.updateLoop();
  }
}

void setup() {
  hiro.begin();
  Serial.begin(9600);

  pinMode(LED_BUILTIN, OUTPUT);

  TaskHandle_t hiroMotionTask;
  xTaskCreate(hiroMotion, "HIRO Motion", 2048, nullptr, 1, &hiroMotionTask);

  neutralStance(hiro);

  while (!Serial) {
    ; // Wait for native USB serial to connect, if required.
  }

  Serial.println("Hello! My name is H.I.R.O!");
}

void loop() {}
```

Send `0`–`4` through the Arduino Serial Monitor:

| Command | Action |
|---|---|
| `0` | Neutral stance |
| `1` | Walk forward |
| `2` | Walk backward |
| `3` | Rotate counterclockwise |
| `4` | Rotate clockwise |

Movement continues in a FreeRTOS task, while each call updates the current `MotionNode` phase. Sending a new command replaces the active movement and resets the motion state. The complete example also includes status LED tasks and is available in [`examples/HIRO_RealTime_Serial/`](/C:/Users/josep/Documents/Arduino/libraries/HIRO_RealTime/examples/HIRO_RealTime_Serial).

## Core API

### Servo Helpers

```cpp
int angleToPulse(int angle);
bool rtMove(Servo &servo, int target, int increment);
bool subMovement(
    HIRO &hiro,
    Servo *servo[],
    int target[],
    int increment[],
    int mods[],
    int numServos
);
void hiroDelay(uint32_t ms);
```

- `angleToPulse()` maps a 0–180 degree angle to the servo pulse range used by this library.
- `rtMove()` moves one servo toward a target by at most `increment` on each call and returns `true` when the target is reached.
- `subMovement()` moves multiple servos simultaneously and returns `true` when every servo has reached its target.
- `mods[]` adds an optional target offset to each servo.
- `hiroDelay()` uses FreeRTOS `vTaskDelay()` when a running FreeRTOS scheduler is available; otherwise it uses Arduino `delay()`.

### Walking

```cpp
bool neutralStanceRT(HIRO &hiro);

void walkForwardRT(
    HIRO &hiro,
    int stance,
    int step,
    int stride,
    int speed,
    int trim,
    MotionNode *phaseNode
);

void walkBackwardRT(
    HIRO &hiro,
    int stance,
    int step,
    int stride,
    int speed,
    int trim,
    MotionNode *phaseNode
);

void rotateClockwiseRT(
    HIRO &hiro,
    int stance,
    int step,
    int stride,
    int speed,
    MotionNode *phaseNode
);

void rotateCounterClockwiseRT(
    HIRO &hiro,
    int stance,
    int step,
    int stride,
    int speed,
    MotionNode *phaseNode
);
```

| Parameter | Purpose |
|---|---|
| `stance` | Feet angle used by the stance/lowering phase |
| `step` | Amount each raised foot angle changes |
| `stride` | Shoulder angle change used during the step |
| `speed` | Servo movement increment per call |
| `trim` | Left/right gait adjustment for forward and backward walking |
| `phaseNode` | Persistent object that records the current gait phase |

Larger `speed` values move the servos faster but with fewer intermediate updates. Choose values carefully based on the robot, power supply, and mechanical limits.

## Tracking Motion State

Create one `MotionNode` for the start of a movement:

```cpp
MotionNode walkPhase(0);
```

Walking and rotation functions add child nodes automatically to track sub-phases. To reset a completed or interrupted movement:

```cpp
walkPhase.setStep(0);
walkPhase.detachBody();
```

Be careful when calling `detachBody()`: it deletes dynamically created child nodes and should only be used while those nodes are no longer needed.

## Counting Loops

`LoopCounter` can track full motion-state cycles:

```cpp
MotionNode head(0);
LoopCounter counter(0, &head);

// Call walkForwardRT(...) or another phase-changing function,
// then update the count:
int completedLoops = counter.updateLoop();
```

Call `updateLoop()` from the same loop in which the motion advances:

```cpp
counter.reset();
```

## FreeRTOS

The library checks for `__FREERTOS`, `FreeRTOS.h`, and `task.h` through the library's function implementation.

When using FreeRTOS and the scheduler is running, `hiroDelay()` delegates to `vTaskDelay()`; otherwise it uses Arduino `delay()`.

## Safety

- Use a properly rated power supply for the servos and Raspberry Pi Pico.
- Keep the robot clear of people and obstacles during testing.
- Start with small `step`, `stride`, and `speed` values.
- Verify every servo angle before running a full gait.
- Disconnect power when installing or changing wiring.

## Project Structure

```text
src/
  HIRO_RealTime.h                Public umbrella header
  HIRO_RealTime_Function.cpp     Servo movement helpers
  HIRO_RealTime_Functions.h
  HIRO_RealTime_Walk.cpp         Walking and rotation routines
  HIRO_RealTime_Walk.h
  LoopCounter.cpp / LoopCounter.h
  MotionNode.cpp / MotionNode.h
```

## Contributing

Issues and pull requests are welcome. Please include:

- The board package and Arduino/IDE version used
- A minimal sketch that demonstrates the problem
- Servo or wiring details that may affect movement
- Steps to reproduce the issue

## License

This project is licensed under the [MIT License](LICENSE).

## Acknowledgement

The first known interruptible movement implementation for the H.I.R.O. Model TR-01-A was created by Pedro Maya, 2026 Vanguard Captain and IEEE President at Texas A&M University. The HIRO Real Time library acknowledges his contribution to the Takamori Robot community.