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

**Serial Tuning Console (`m`)**

<img src="gallery/Sn%C3%ADmka%20obrazovky%202026-12-31%20090925.png" alt="Serial Tuning Console" width="900" /><br>
<sub>Live ANSI tuning console modifying P0x–P3z & stepTime</sub>

<table>
  <tr>
    <td width="45%" valign="top">
      <img src="gallery/Sn%C3%ADmka%20obrazovky%202026-12-31%20090945.png" alt="Nonstop Gait Monitor Output" width="380" />
    </td>
    <td width="55%" valign="middle">
      <h3>Nonstop Gait Monitor Output</h3>
      <p>Continuous UART telemetry printed when console menu mode is off (<code>!menuMode</code>), showing the active leg channel, phase (<code>Swing</code> vs <code>Stance</code>), and solved Cartesian foot coordinates (<code>X</code>, <code>Z</code>, <code>Y</code>).</p>
      <ul>
        <li><b>Swing phase:</b> follows the cubic Bezier curve from <code>(P0x, P0z)</code> through <code>P1</code> and <code>P2</code> to <code>(P3x, P3z)</code>.</li>
        <li><b>Stance phase:</b> linearly interpolates back from <code>P3x</code> to <code>P0x</code> at ground height <code>P0z</code>.</li>
        <li><b>Silent tuning:</b> entering <code>m</code> or <code>menu</code> suppresses this log spam so edits stay readable while the servos keep stepping.</li>
        <li><b>Safety hold:</b> changing a parameter or exiting with <code>exit</code>/<code>run</code> arms a 1-second pause before the next gait tick.</li>
      </ul>
    </td>
  </tr>
</table>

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
