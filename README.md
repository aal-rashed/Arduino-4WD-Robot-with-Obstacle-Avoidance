# Arduino 4WD Robot with Obstacle Avoidance
### التحكم في 4 محركات DC عبر L293D + محرك سرفو + حساس ألتراسونيك لتفادي العوائق

A tank-drive robot controlled by an Arduino Uno, using two L293D motor driver chips to run four DC motors (paired left/right), plus a servo-mounted ultrasonic sensor for real-time obstacle avoidance.

بُني ومُحاكى بالكامل على **Tinkercad Circuits**.

---

## 📋 Overview / نظرة عامة

**Part 1 — Motion sequence:**
- Forward for 30 seconds
- Backward for 60 seconds
- Alternating right/left turns for 60 seconds (switches direction every 5 seconds)

**Part 2 — Obstacle avoidance:**
- An ultrasonic sensor continuously measures the distance ahead
- If an obstacle is detected at 10 cm or closer, all motors stop immediately
- A servo sweeps left and right to scan the area, then the robot turns toward the clearer side before resuming
  
<img width="1298" height="1210" alt="Arduino 4WD Robot with Obstacle Avoidance" src="https://github.com/user-attachments/assets/3f6558f8-a4d2-4e11-b2ae-684d388dfc7f" />

---

## 🔧 Components / المكونات

| Component | Qty |
|---|---|
| Arduino Uno | 1 |
| L293D Motor Driver IC | 2 |
| DC Motor | 4 |
| Servo Motor (SG90 or similar) | 1 |
| Ultrasonic Sensor (HC-SR04) | 1 |
| 9V Battery | 1 |

---

## 🔌 Wiring

### Arduino → L293D control pins (shared between both chips)

| Arduino Pin | L293D #1 | L293D #2 | Controls |
|---|---|---|---|
| D5 | EN1,2 | EN1,2 | Left-side motor speed |
| D6 | EN3,4 | EN3,4 | Right-side motor speed |
| D7 | IN1 | IN1 | Left-side direction (A) |
| D8 | IN2 | IN2 | Left-side direction (B) |
| D9 | IN3 | IN3 | Right-side direction (A) |
| D10 | IN4 | IN4 | Right-side direction (B) |

Since both chips share the same control lines, **Motor 1 + Motor 3 always move together (left side)** and **Motor 2 + Motor 4 always move together (right side)** — a standard tank-drive layout for 4 motors using just 6 Arduino pins.

### L293D → DC motors

| Chip | OUT pin | Motor wire |
|---|---|---|
| L293D #1 | OUT1 | Motor 1, terminal A |
| L293D #1 | OUT2 | Motor 1, terminal B |
| L293D #1 | OUT3 | Motor 2, terminal A |
| L293D #1 | OUT4 | Motor 2, terminal B |
| L293D #2 | OUT1 | Motor 3, terminal A |
| L293D #2 | OUT2 | Motor 3, terminal B |
| L293D #2 | OUT3 | Motor 4, terminal A |
| L293D #2 | OUT4 | Motor 4, terminal B |

### Power

| From | To |
|---|---|
| Arduino 5V | Both L293D Vcc1 (pin 16, logic power) |
| 9V battery (+) | Both L293D Vcc2 (pin 8, motor power) |
| 9V battery (−) | Arduino GND (shared ground — required) |

### Servo & ultrasonic sensor

| Part | Wire | Arduino pin |
|---|---|---|
| Servo | Signal (orange/yellow) | A0 |
| Servo | Power (red) | 5V |
| Servo | Ground (brown/black) | GND |
| HC-SR04 | VCC | 5V |
| HC-SR04 | GND | GND |
| HC-SR04 | TRIG | A1 |
| HC-SR04 | ECHO | A2 |

⚠️ **Important:** all grounds (Arduino, battery, both L293D chips, servo, sensor) must be tied together on a common ground rail, or the circuit won't work correctly.

---

## 💻 Code

The full sketch is in [`sketch.ino`](./sketch.ino). It runs identically in Tinkercad Circuits and on real hardware — no changes needed either way.

Key logic:
- `moveForward()`, `moveBackward()`, `turnLeft()`, `turnRight()` — set direction + speed for both motor sides
- `getDistanceCM()` — reads the ultrasonic sensor
- `handleObstacle()` — stops the robot, sweeps the servo to scan left/right, and turns toward the clearer direction
- The main sequence in `loop()` continuously checks for obstacles while running the forward/backward/turn sequence

---

## ▶️ How to run

1. Open [Tinkercad Circuits](https://www.tinkercad.com/circuits)
2. Create a new circuit and add the components listed above
3. Wire everything according to the tables above
4. Paste the contents of `sketch.ino` into the code editor (Text/Blocks toggle → Text)
5. Click **Start Simulation**

---

## 📁 Repository structure

```
.
├── sketch.ino     # Arduino source code
└── README.md      # This file
```

## Tinkercad Link
https://www.tinkercad.com/things/jKB3GwuXB3o/editel?returnTo=%2Fdashboard&sharecode=agO6OwFcp-WHN0AeE8g-lB58-zQ7BweyUgKPL-Dftc4
