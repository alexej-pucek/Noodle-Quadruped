<div align="center">

# Noodle-Quadruped

**Open-source 12-DOF quadruped robot with ESP32-H2 real-time IK/gait control, LDS02RR 2D LiDAR, and ROS 2 Jazzy on Ubuntu**

[![License: MIT](https://img.shields.io/badge/License-MIT-22c55e.svg)](LICENSE)
[![Status](https://img.shields.io/badge/Status-Active%20Build-f59e0b.svg)](#roadmap)
[![MCU](https://img.shields.io/badge/MCU-ESP32--H2%20Zero-0ea5e9.svg)](#repository-structure)
[![ROS 2](https://img.shields.io/badge/ROS%202-Jazzy-6366f1.svg)](#system-architecture)

![Noodle Quadruped](gallery/photo1.png)

</div>

## Overview

**Noodle** is a custom-built, 12-DOF four-legged robot designed from first principles—combining 3D-printed parallelogram linkage legs, custom C++ inverse kinematics and Bézier swing trajectories on a **Waveshare ESP32-H2 Zero**, a **PCA9685** servo driver, a salvaged **Xiaomi LDS02RR** 2D LiDAR, and an **Intel NUC DN2820FYK** running **Ubuntu 24.x + ROS 2 Jazzy** for higher-level mapping and navigation.

## Key Features

- **Real-Time Embedded Gait & IK (`src/ik.cpp`, `src/gait.cpp`)** — Geometric 3D leg IK with `D_limit` and `O2_limit` guards, cubic Bézier swing curves, linear stance interpolation, and diagonal trot phasing.
- **Live Serial Tuning Console (`src/console.cpp`)** — Edit `P0x`–`P3z` and `stepTime` over UART (`m` / `menu`, `exit` / `run`), silence gait debug prints while in menu mode, and arm a 1-second hold after edits or exit.
- **Perception Pipeline (`src/lidar.cpp`)** — UART packet parser for the **LDS02RR** LiDAR with PWM motor control (`MOT_EN` on GPIO 15) and batched scan output.
- **Split Compute & Power Architecture** — Low-level servo/IK timing on ESP32-H2 Zero paired with an Intel NUC for ROS 2 Jazzy workflows, backed by dual-rail power distribution.

## System Architecture

```text
+-----------------------------------+          UART / Serial          +-----------------------------------+
|      Intel NUC (DN2820FYK)        | <-----------------------------> |       ESP32-H2 Zero (MCU)         |
|  Ubuntu 24.x · ROS 2 Jazzy        |                                 |  PlatformIO · IK · Bézier Gait    |
|  SLAM · Nav2 · RViz2              |                                 |  Live Console (P0x..P3z, stepTime)|
+-----------------------------------+                                 +-----------------+-----------------+
                                                                                        | I2C (GPIO 4/5, 0x40)
                                                                                        v
+-----------------------------------+          UART (RX 17)           +-----------------------------------+
|     Xiaomi LDS02RR 2D LiDAR       | ------------------------------> |      Adafruit PCA9685 Driver      |
|  PWM Motor Drive (GPIO 15)        |                                 |  50 Hz · 12x 270° Servos (12kg·cm)|
+-----------------------------------+                                 +-----------------------------------+
