# DC Motor Speed Control (Arduino Uno)

Speed control for DC motors using an Arduino Uno, an L298N-style dual H-bridge motor driver, and a potentiometer.

## Wiring

| Component Pin | Arduino Uno Pin | Notes |
| --- | --- | --- |
| `IN1` | `D4` | Motor A direction |
| `IN2` | `D5` | Motor A direction |
| `IN3` | `D6` | Motor B direction |
| `IN4` | `D7` | Motor B direction |
| `ENA` | `D8` | Move to `D3` (or `D10`/`D11`) for smooth PWM on Motor A |
| `ENB` | `D9` | Hardware PWM (`~9`) for smooth speed on Motor B |
| Potentiometer Wiper | `A0` | Outer pins to `5V` and `GND` (Uno cannot `analogRead` on `D10`) |

> Make sure motor driver `GND` and Arduino `GND` are connected together, and remove any `ENA`/`ENB` jumper caps on the driver board.

## Compile & Upload

```bash
arduino-cli compile --fqbn arduino:avr:uno .
arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno .
```
