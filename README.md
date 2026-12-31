<div align="center">

# Noodle-Quadruped

**Open-source 12-DOF quadruped robot engineered from first principles — custom 3D-printed parallelogram legs, C++ inverse kinematics & Bézier trot gait on ESP32-H2, salvaged Xiaomi LDS02RR 2D LiDAR, and ROS 2 Jazzy on Ubuntu.**

<p>
  <a href="LICENSE"><img src="https://img.shields.io/badge/License-MIT-10b981?style=for-the-badge&logo=opensourceinitiative&logoColor=white" alt="License: MIT" /></a>
  <img src="https://img.shields.io/badge/Status-Active_Development-f59e0b?style=for-the-badge&logo=git&logoColor=white" alt="Status: Active Development" />
  <img src="https://img.shields.io/badge/C++-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++" />
  <img src="https://img.shields.io/badge/PlatformIO-Build-F5822A?style=for-the-badge&logo=platformio&logoColor=white" alt="PlatformIO" />
</p>
<p>
  <img src="https://img.shields.io/badge/MCU-ESP32--H2_Zero-E7352C?style=for-the-badge&logo=espressif&logoColor=white" alt="ESP32-H2 Zero" />
  <img src="https://img.shields.io/badge/ROS_2-Jazzy-22314E?style=for-the-badge&logo=ros&logoColor=white" alt="ROS 2 Jazzy" />
  <img src="https://img.shields.io/badge/Ubuntu-24.04_LTS-E95420?style=for-the-badge&logo=ubuntu&logoColor=white" alt="Ubuntu 24.04" />
  <img src="https://img.shields.io/badge/CAD-Fusion_360-0696D7?style=for-the-badge&logo=autodesk&logoColor=white" alt="Fusion 360" />
</p>

<br />

<img src="gallery/photo1.png" alt="Noodle Quadruped Hero Shot" width="820" />

<p>
  <a href="#overview"><b>Overview</b></a> •
  <a href="#gallery--demos"><b>Gallery</b></a> •
  <a href="#system-architecture"><b>Architecture</b></a> •
  <a href="#hardware--bill-of-materials"><b>Hardware</b></a> •
  <a href="#kinematics--gait-engine"><b>Kinematics & Gait</b></a> •
  <a href="#live-serial-tuning-console"><b>Serial Console</b></a> •
  <a href="#getting-started"><b>Quick Start</b></a> •
  <a href="#roadmap"><b>Roadmap</b></a>
</p>

</div>

---

## Overview

**Noodle** is a custom-built, 12-degree-of-freedom (12-DOF) quadruped robot designed and built from scratch to explore real-world robotics across mechanical CAD, embedded C++ control, inverse kinematics, sensor reverse-engineering, and autonomous navigation.

Instead of relying on off-the-shelf quadruped kits or black-box motion libraries, every layer of Noodle is engineered from first principles:
- **Mechanically:** 3D-printed parallelogram linkage legs modeled in Fusion 360 to keep knee actuators mounted near the hip, reducing leg inertia.
- **On the Microcontroller:** Analytic/geometric inverse kinematics (`ik.cpp`), cubic Bézier swing curves and linear stance interpolation (`gait.cpp`), and a non-blocking live ANSI serial tuning console (`console.cpp`) running on a **Waveshare ESP32-H2 Zero**.
- **On the High-Level Computer:** An **Intel NUC DN2820FYK** running **Ubuntu 24.04 + ROS 2 Jazzy**, paired with a salvaged **Xiaomi LDS02RR 2D LiDAR** for mapping, SLAM, and future Nav2 autonomous navigation.

---

## Key Features

<table>
  <tr>
    <td width="50%" valign="top">
      <h3>Split-Brain Compute</h3>
      Offloads real-time PWM timing, IK math, and gait execution to an <b>ESP32-H2 Zero</b>, while dedicating an <b>Intel NUC (ROS 2 Jazzy)</b> to LiDAR processing, RViz2 visualization, SLAM, and Nav2.
    </td>
    <td width="50%" valign="top">
      <h3>Custom Geometric IK</h3>
      Solves joint angles in real time using link dimensions (<code>L2=100mm</code>, <code>L3=130mm</code>, <code>L4=30mm</code>, <code>L5=30mm</code>, <code>L6=27.1mm</code>, <code>L7=40mm</code>) with explicit <code>D_limit</code> and <code>O2_limit</code> safety guards.
    </td>
  </tr>
  <tr>
    <td width="50%" valign="top">
      <h3>Bézier Trot Gait Engine</h3>
      Combines cubic Bézier swing trajectories with linear stance interpolation across diagonal leg pairs (<code>FR+BL</code> vs <code>FL+BR</code>) offset by <code>0.5</code> phase.
    </td>
    <td width="50%" valign="top">
      <h3>Live ANSI Serial Tuning</h3>
      Modify control points (<code>P0x–P3z</code>) and <code>stepTime</code> live over USB serial without reflashing; gait continues running silently while a 1-second safety hold triggers on edits or exit.
    </td>
  </tr>
  <tr>
    <td width="50%" valign="top">
      <h3>Salvaged 2D LiDAR Pipeline</h3>
      Custom UART packet parser (<code>0xFA</code> sync, 22-byte frames) for the <b>Xiaomi LDS02RR</b> with hardware PWM motor speed control on GPIO 15 and batched scan output.
    </td>
    <td width="50%" valign="top">
      <h3>Dual-Rail Power Architecture</h3>
      Isolates high-current servo spikes (regulated via a 30A HW-920 step-down converter) from the Intel NUC compute battery to prevent brownouts during dynamic gaits.
    </td>
  </tr>
</table>

---

## Gallery & Demos

### Bench Gait & Hardware Shots
| Trot Gait Demo (GIF) | Wiring & Power Harness |
| :---: | :---: |
| <img src="gallery/IMG_1775-ezgif.com-video-to-gif-converter.gif" alt="Trot Gait Demo" width="420" /><br><sub>Live Bézier trot cycle on bench</sub> | <img src="gallery/IMG_1770.png" alt="Wiring and Power" width="420" /><br><sub>ESP32-H2, PCA9685, bench power & LiDAR harness</sub> |

| Assembly Angle 1 | Assembly Angle 2 |
| :---: | :---: |
| <img src="gallery/IMG_1771.png" alt="Assembly Angle 1" width="420" /><br><sub>Chassis & leg mount inspection</sub> | <img src="gallery/IMG_1772.png" alt="Assembly Angle 2" width="420" /><br><sub>Servo & linkage routing</sub> |

| Assembly Angle 3 | Hero Profile |
| :---: | :---: |
| <img src="gallery/IMG_1773.png" alt="Assembly Angle 3" width="420" /><br><sub>Rear / side clearance check</sub> | <img src="gallery/photo1.png" alt="Hero Profile" width="420" /><br><sub>Full 12-DOF stance profile</sub> |

### Serial Console & CAD Captures

| Serial Tuning Console (`m`) |
| :---: |
| <img src="gallery/Sn%C3%ADmka%20obrazovky%202026-12-31%20090925.png" alt="Serial Tuning Console" width="840" /><br><sub>Live ANSI tuning console modifying P0x–P3z & stepTime</sub> |

| Monitor Output | Telemetry Breakdown |
| :---: | :--- |
| <img src="gallery/Sn%C3%ADmka%20obrazovky%202026-12-31%20090945.png" alt="Nonstop Gait Monitor Output" width="260" /> | **Nonstop Gait Monitor Output**<br><br>Continuous UART telemetry printed when console menu mode is off (`!menuMode`), showing active leg channel, phase (`Swing` vs `Stance`), and solved foot coordinates (`X`, `Z`, `Y`).<br><br>- **Swing phase:** cubic Bezier curve from `(P0x, P0z)` via `P1`/`P2` to `(P3x, P3z)`.<br>- **Stance phase:** linear return from `P3x` to `P0x` at `P0z`.<br>- **Silent tuning:** `m` / `menu` hides logs while servos keep stepping.<br>- **Safety hold:** edits or `exit`/`run` trigger a 1s pause. |

| CAD View 1 | CAD View 2 |
| :---: | :---: |
| <img src="gallery/Sn%C3%ADmka%20obrazovky%202026-12-31%20091229.png" alt="CAD View 1" width="420" /><br><sub>Parallelogram leg linkage & servo mounts</sub> | <img src="gallery/Sn%C3%ADmka%20obrazovky%202026-12-31%20091246.png" alt="CAD View 2" width="420" /><br><sub>Additional linkage / assembly capture</sub> |

---

## System Architecture

```mermaid
flowchart TB
    subgraph NUC["Intel NUC (DN2820FYK) — Ubuntu 24 + ROS 2 Jazzy"]
        ROS["SLAM / Nav2 / RViz2"]
    end

    subgraph MCU["Waveshare ESP32-H2 Zero (PlatformIO C++)"]
        CON["console.cpp — Live Serial Tuning"]
        GAIT["gait.cpp — Bézier Trot Engine"]
        IK["ik.cpp — Geometric IK Solver"]
        LID["lidar.cpp — LDS02RR UART Parser"]
        CON --> GAIT --> IK
    end

    subgraph HW["Actuators & Sensors"]
        PCA["Adafruit PCA9685 — I2C 0x40, 50 Hz"]
        SRV["12x 270° Servos — 12 kg·cm Class"]
        LDS["Xiaomi LDS02RR — 2D 360° LiDAR"]
    end

    ROS <-->|"USB Serial (115200 baud)"| MCU
    IK -->|"Wire (GPIO 4/5)"| PCA --> SRV
    LDS -->|"UART RX (GPIO 17)"| LID
    LID -->|"PWM MOT_EN (GPIO 15)"| LDS
```

### Gait Phase Cycle
Each leg runs on a normalized phase $t \in [0.0, 1.0)$:
- **`0.0 → 0.5` (Swing Phase):** Foot lifts and follows a cubic **Bézier curve** from `(P0x, P0z)` through `(P1x, P1z)` and `(P2x, P2z)` to `(P3x, P3z)`.
- **`0.5 → 1.0` (Stance Phase):** Foot maintains ground height `P0z` and drives backward linearly from `P3x` to `P0x` to propel the chassis forward.
- Diagonal pairs (`Front Right + Back Left` and `Front Left + Back Right`) run `0.5` phase apart for a continuous trot.

---

## Hardware & Bill of Materials

| Subsystem | Component | Specification / Notes |
| :--- | :--- | :--- |
| Low-Level MCU | Waveshare ESP32-H2 Zero | I2C `SDA=GPIO 4`, `SCL=GPIO 5`, USB Serial `115200` baud |
| Servo Driver | PCA9685 (16-Ch 12-bit PWM) | Address `0x40`, `27 MHz` osc, `50 Hz`, `SERVOMIN=110`, `SERVOMAX=510` |
| Actuators | 12x High-Torque 270° Servos | `12 kg·cm` class, channels `0–11` (3 per leg) |
| 2D LiDAR | Xiaomi LDS02RR (salvaged) | `RX=GPIO 17`, `TX_DUMMY=GPIO 16`, `MOT_EN=GPIO 15` (1 kHz PWM) |
| Onboard Computer | Intel NUC DN2820FYK | Ubuntu 24.04 LTS + ROS 2 Jazzy |
| Power Regulation | Dual-Battery + HW-920 30A Buck | Dedicated high-current servo/MCU rail, isolated NUC rail (bench PSU for testing) |
| Chassis & Legs | 3D-Printed Parts | Designed in Fusion 360, parallelogram linkages |

### Servo Channel Mapping
| Leg | Hip / Upper (`ch1`) | Knee / Lower (`ch2`) | Abduction (`ch3`) |
| :--- | :---: | :---: | :---: |
| Front Right | `0` (`160° - θ1`) | `1` (`150° - θ2`) | `2` (`90° + θ3`) |
| Front Left | `3` (`θ1`) | `4` (`θ2`) | `5` (`80° + θ3`) |
| Back Right | `6` (`129° - θ1`) | `7` (`85° - θ2`) | `8` (`100° + θ3`) |
| Back Left | `9` (`15° + θ1`) | `10` (`30° + θ2`) | `11` (`70° + θ3`) |

---

## Kinematics & Gait Engine

All mechanical dimensions and safety bounds are defined directly in `src/ik.cpp`:

| Parameter | Value | Description |
| :--- | :---: | :--- |
| `L2` | `100.0 mm` | Upper leg link length |
| `L3` | `130.0 mm` | Lower leg link length |
| `L4`, `L5`, `L6`, `L7`, `L8` | `30.0`, `30.0`, `27.1`, `40.0`, `14.3 mm` | Parallelogram bell-crank & pushrod geometry |
| `Sx`, `Sz` | `22.0 mm`, `20.3 mm` | Servo 2 pivot offset |
| `D_limit` | `170.0 mm` | Maximum hip-to-foot extension before aborting IK |
| `O2_limit` | `70.0°` | Maximum safe knee servo angle before aborting IK |

Default Bézier gait parameters in `src/main.cpp`:
```cpp
unsigned long stepTime = 500; // Full step cycle duration (ms)
float P0x = -40.0f, P1x = -70.0f, P2x = 80.0f, P3x = 50.0f;
float P0z = 160.0f, P1z = 93.33f, P2z = 93.33f, P3z = 160.0f;
```

---

## Live Serial Tuning Console

Connect at **`115200` baud** (with line endings enabled) to tune Noodle's gait in real time without reflashing:

| Command | Action |
| :--- | :--- |
| `m` or `menu` | Enter console mode: silences gait debug spam while keeping motion running, displays all current parameters |
| `P0x=-35, P1z=100` | Update one or more Bézier control points live (comma-separated) |
| `stepTime=700` | Change full gait cycle duration in milliseconds |
| `exit` or `run` | Exit console mode, pause gait for 1 second (`holdUntil`), then resume verbose logging |

---

## Repository Structure

```text
Noodle-Quadruped/
├── include/
│   ├── colors.h        # ANSI escape codes for colorized serial output
│   ├── console.h       # Menu state, holdUntil timer & parameter table declarations
│   ├── gait.h          # Shared Bézier/stepTime externs & leg movement API
│   ├── ik.h            # ServoData struct & IKcalculation() declaration
│   ├── lidar.h         # LDS02RR setup & loop declarations
│   └── utils.h         # PCA9685 PWM constants, math helpers & debug output
├── src/
│   ├── main.cpp        # Hardware init, neutral stand pose, main control loop
│   ├── console.cpp     # Non-blocking serial buffer, parser & 1s hold logic
│   ├── gait.cpp        # Cubic Bézier swing, linear stance & leg channel offsets
│   ├── ik.cpp          # Geometric inverse kinematics with range & NaN checks
│   ├── lidar.cpp       # Xiaomi LDS02RR UART packet parser & motor PWM driver
│   └── utils.cpp       # Trig utilities, clamp/arccosf & PCA9685 write helper
├── gallery/            # Photos, GIFs, CAD renders & serial screenshots
├── LICENSE             # MIT License
└── README.md
```

---

## Getting Started

### Prerequisites
- **VS Code** + **PlatformIO** extension (for ESP32-H2 firmware)
- **Adafruit PWM Servo Driver Library**
- **Ubuntu 24.04 + ROS 2 Jazzy** on the onboard Intel NUC (for LiDAR/SLAM)

### Build & Flash Firmware
1. Clone the repository:
   ```bash
   git clone https://github.com/alexej-pucek/Noodle-Quadruped.git
   cd Noodle-Quadruped
   ```
2. Open the folder in **VS Code with PlatformIO**.
3. Double-check `Wire.begin(4, 5)` and your per-leg servo offsets in `src/main.cpp` and `src/gait.cpp` **before** connecting servo power.
4. Build and upload to your **ESP32-H2 Zero**, then open the Serial Monitor at **`115200` baud**.
5. Place Noodle on a bench stand for first power-up, verify neutral stance, and type `m` to start tuning.

---

## Known Limitations (Active WIP)

- **Yaw / Abduction (`servo3`):** Y-axis rotation math is stubbed (`servos.servo3 = 0.0f`) in `src/ik.cpp`.
- **270° Servo Mapping:** `setServoAngle()` in `src/utils.cpp` currently constrains angles to `0–180` as an `int`.
- **LiDAR Serial Contention:** `lidarsetup()` is commented out in `src/main.cpp` because `lidarloop()` also reads `Serial` for `START`/`STOP`/`SPEED` commands; these will be separated before enabling both concurrently.

---

## Roadmap

- [x] Custom 3D-printed chassis & parallelogram linkage legs
- [x] Geometric 2-DOF sagittal IK solver with `D_limit` & `O2_limit` guards
- [x] Cubic Bézier trot gait engine with diagonal phasing
- [x] Live ANSI serial tuning console with silent mode & 1-second safety hold
- [x] Reverse-engineered Xiaomi LDS02RR 2D LiDAR parser & RViz2 visualization
- [ ] Full 3-DOF IK (enable `servo3` abduction/yaw rotation)
- [ ] Upgrade `setServoAngle()` to floating-point 270° mapping
- [ ] Separate serial protocol for ESP32 ↔ Intel NUC (`START`/`STOP`/telemetry)
- [ ] IMU-based pitch/roll stabilization loop
- [ ] Full SLAM & Nav2 autonomous navigation stack on ROS 2 Jazzy

---

<div align="center">

## License

Distributed under the **MIT License** — see [`LICENSE`](LICENSE) for details.

**Built from scratch by [Alexej Puček](https://github.com/alexej-pucek)** · If you find this project interesting, consider leaving a star.

</div>
