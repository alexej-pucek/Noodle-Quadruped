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

![Noodle Quadruped Hero Shot](gallery/photo1.png)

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

**Noodle** is a custom-built, 12-degree-of-freedom (12-DOF) quadruped robot designed and built from scratch to explore real-world robotics across mechanical CAD, embedded C++ control, inverse kinematics, sensor reverse-engineering, and autonomous navigation[cite: 1, 2, 3, 4, 5, 17].

Instead of relying on off-the-shelf quadruped kits or black-box motion libraries, every layer of Noodle is engineered from first principles:
- **Mechanically:** 3D-printed parallelogram linkage legs modeled in Fusion 360 to keep knee actuators mounted near the hip, reducing leg inertia.
- **On the Microcontroller:** Analytic/geometric inverse kinematics (`ik.cpp`), cubic Bézier swing curves and linear stance interpolation (`gait.cpp`), and a non-blocking live ANSI serial tuning console (`console.cpp`) running on a **Waveshare ESP32-H2 Zero**.
- **On the High-Level Computer:** An **Intel NUC DN2820FYK** running **Ubuntu 24.04 + ROS 2 Jazzy**, paired with a salvaged **Xiaomi LDS02RR 2D LiDAR** for mapping, SLAM, and future Nav2 autonomous navigation[cite: 1, 2, 3, 4, 5, 17].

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
      Modify control points (<code>P0x–P3z</code>) and <code>stepTime</code> live over USB serial without reflashing—gait continues running silently while a 1-second safety hold triggers on edits or exit.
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

> Drop your screenshots and clips into `gallery/` using the filenames below (or update the paths).

### Walking & Bench Tests
| Front / Profile View | Trot Gait Demo (GIF) |
| :---: | :---: |
| ![Side View](gallery/side-view.png)<br><sub>*Full chassis & leg assembly*</sub> | ![Trot Demo](gallery/IMG_1775-ezgif.com-video-to-gif-converter.gif)<br><sub>*Live Bézier trot cycle on bench*</sub> |

### Software, CAD & Perception
| Serial Tuning Console (`m`) | Gait Output |
| :---: | :---: |
| ![Serial Console](gallery/Snímka obrazovky 2026-12-31 090925.png)<br><sub>*Live ANSI tuning console modifying `P0x–P3z` & `stepTime`*</sub> | ![Monitor Output](gallery/Snímka obrazovky 2026-12-31 090945.png)<br><sub>*Nonstop gait output*</sub> |

| Fusion 360 Leg Linkage | Wiring & Power Distribution |
| :---: | :---: |
| ![CAD Linkage](gallery/Snímka obrazovky 2026-12-31 091229.png)<br><sub>*Parallelogram leg mechanism & servo mounts*</sub> | ![Wiring](gallery/IMG_1770.png)<br><sub>*ESP32-H2, PCA9685, AC Wall adapter (for now) & LiDAR harness*</sub> |

---

## System Architecture

```mermaid
flowchart LR
    subgraph NUC["Intel NUC (DN2820FYK) — Ubuntu 24 + ROS 2 Jazzy"]
        ROS[SLAM / Nav2 / RViz2]
    end

    subgraph MCU["Waveshare ESP32-H2 Zero (PlatformIO C++)"]
        CON["console.cpp\nLive Serial Tuning"]
        GAIT["gait.cpp\nBézier Trot Engine"]
        IK["ik.cpp\nGeometric IK Solver"]
        LID["lidar.cpp\nLDS02RR UART Parser"]
        CON --> GAIT --> IK
    end

    subgraph HW["Actuators & Sensors"]
        PCA["Adafruit PCA9685\nI2C 0x40 · 50 Hz"]
        SRV["12x 270° Servos\n(12 kg·cm Class)"]
        LDS["Xiaomi LDS02RR\n2D 360° LiDAR"]
    end

    ROS <-->|"USB Serial (115200 baud)"| MCU
    IK -->|"Wire (GPIO 4/5)"| PCA --> SRV
    LDS -->|"UART RX (GPIO 17)"| LID
    LID -->|"PWM MOT_EN (GPIO 15)"| LDS
