

# Hybrid FSO Morse Communication & Security Terminal
### *EEE1002 Lab Project — MARK 2*

A dual-purpose laser communication and tripwire security system built with two Arduino stations and a free-space optical (FSO) link.

---

## 🎯 What It Does

**Communication Mode** — Type any text into the Serial Monitor of the transmitter. The Arduino converts it to Morse code and fires the laser in millisecond-timed optical pulses. The receiver measures each pulse width with a hardware timer, reconstructs dots and dashes, and instantly decodes them back to human-readable characters.

**Security (Tripwire) Mode** — Press the receiver's button to arm the system. The laser stays continuously on, forming an laser-beam security barrier. If anything breaks the beam, the LDR detects the light loss within milliseconds and the buzzer fires a two-tone alarm. When the path clears, the alarm silences itself and the system re-arms automatically.

---

## 🔧 Hardware

| Component | Qty |
|---|---|
| Arduino Uno / Nano | 2 |
| 650 nm Laser Module (3.3 – 5 V) | 1 |
| LDR (Photoresistor) | 1 |
| 10 kΩ Resistor (Brown-Black-Orange) | 1 |
| Passive Buzzer | 1 |
| Push Button | 2 |
| Breadboard + Jumper Wires | — |

---
<img width="560" height="593" alt="fso2" src="https://github.com/user-attachments/assets/283a0705-7fe7-430c-8e1f-603b3ae0fa1f" />

<img width="588" height="686" alt="fso" src="https://github.com/user-attachments/assets/ae0b055f-0959-43bb-b8cb-fbb3fed8c5e1" />
## 🔌 Wiring

### Transmitter (Verici) Station
```
Laser (+)  ──►  Pin 9
Laser (-)  ──►  GND
Button     ──►  Pin 7  +  GND   (uses internal pull-up, no resistor needed)
```

### Receiver (Alıcı) Station
```
LDR leg 1       ──►  5V
LDR leg 2       ──►  A0
LDR leg 2  ──┤10kΩ├──►  GND    (voltage divider)
Button          ──►  Pin 5  +  GND
Buzzer (+)      ──►  Pin 8
Buzzer (-)      ──►  GND
```

---

## 📊 Calibration Parameters

These values were measured in the lab and set for optimal performance. If your ambient light differs, re-measure and update `THRESHOLD` in `alici.ino`.

| Parameter | Value | Notes |
|---|---|---|
| Laser ON reading (direct hit) | ~1016 | Max LDR output |
| Ambient reading (laser off) | ~740 | Room light only |
| **Decision Threshold** | **850** | Midpoint — acts as hysteresis noise filter |
| Unit Delay (Morse speed) | 200 ms | Change in `verici.ino` to speed up / slow down |
| Dot pulse width | ~200 ms | Receiver accepts 50 – 400 ms |
| Dash pulse width | ~600 ms | Receiver accepts 400 – 1000 ms |
| Inter-character gap | 400 – 900 ms | Triggers letter decode |
| Word / message gap | > 900 ms | Triggers word space |

---

## 📁 Repository Structure

```
hybrid-fso-terminal/
├── verici/
│   └── verici.ino      # Transmitter sketch
├── alici/
│   └── alici.ino       # Receiver sketch
├── docs/
│   └── (add wiring photo or Fritzing diagram here)
└── README.md
```

---

## 🚀 Getting Started

1. Wire both stations as described above.
2. Open `verici/verici.ino` in Arduino IDE and upload to the **Transmitter** Arduino.
3. Open `alici/alici.ino` in Arduino IDE and upload to the **Receiver** Arduino.
4. Open Serial Monitor (9600 baud) on each Arduino.
5. Align the laser so it hits the center of the LDR.
6. Type a message on the transmitter's Serial Monitor and press Enter.
7. Watch the decoded output appear on the receiver's Serial Monitor.
8. Press the receiver's button to arm Security Mode.

---

## 💡 Key Engineering Decisions

- **Voltage Divider on LDR** — Converts variable resistance to a stable 0–1023 analog voltage range readable by `analogRead()`.
- **INPUT_PULLUP on buttons** — Eliminates external pull-down resistors and prevents floating pin noise.
- **Threshold = 850 (midpoint hysteresis)** — Positioned exactly between the laser-on (1016) and ambient (740) values; small ambient fluctuations (±10) never trigger a false alarm.
- **Time-of-Flight timing logic** — The receiver measures the *duration* of light and dark periods rather than sampling at fixed intervals, making it robust against minor clock drift between the two Arduinos.

---

## 📝 License

MIT License — feel free to use, modify, and build on this project.

---

*Built with zero compromises and a lot of calibration runs.*
