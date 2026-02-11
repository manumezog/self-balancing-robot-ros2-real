# 🤖 Self-Balancing Robot: Physical Implementation

> **Transitioning from Simulation to Reality.**
> This repository contains the code deployed on the physical Arduino-based self-balancing robot. It builds upon the theoretical foundations established in the [Simulation Workspace](https://github.com/manumezog/self-balancing-robot-ros2-simulation).

---

## 🎬 Final Result

|                     Success Snapshot                     |                         Balancing Action                          |
| :------------------------------------------------------: | :---------------------------------------------------------------: |
| <img src="galery/assembly-final-happy.jpeg" width="300"> | <video src="galery/videl-final.mp4" width="300" controls></video> |

---

## 🏗️ Design Iterations

The project went through multiple iterations to overcome significant physical instabilities and hardware constraints. By **redistributing the robot's mass further from the pivot point**, I increased the **moment of inertia** around the center of gravity, which effectively slowed down the fall rate and gave the PID controller more time to react.

These iterations were critical due to several hardware challenges:

- 📉 **Voltage Drop:** Significant power loss across the motor driver.
- 🔋 **Power Limitations:** Limited discharge rate from the battery pack.
- ⚙️ **Mechanical Slack:** Backlash and play in the wheel axes and motor couplings.

|                         Iteration 1                         |                         Iteration 2                          |                         Iteration 3                         |
| :---------------------------------------------------------: | :----------------------------------------------------------: | :---------------------------------------------------------: |
| ![Iteration 1](galery/assembly-first-design-iteration.jpeg) | ![Iteration 2](galery/assembly-second-design-iteration.jpeg) | ![Iteration 3](galery/assembly-third-design-iteration.jpeg) |

---

## 🧩 Chassis & Components

Preparation of the core components and structural frame.

|              Chassis Setup               |               Electronics Layout 1                |               Electronics Layout 2                |
| :--------------------------------------: | :-----------------------------------------------: | :-----------------------------------------------: |
| ![Chassis](galery/assembly-chassis.jpeg) | ![Components 1](galery/assembly-components1.jpeg) | ![Components 2](galery/assembly-components2.jpeg) |

---

## 📂 Directory Structure & Scripts

The code is organized into three main stages of development: testing, calibration, and production.

### 🚀 1. Production (`assembled_production/`)

**File:** `production_final.ino`  
This is the core firmware for the assembled robot. It implements a full PID control loop to maintain upright balance.

- **Logic:** Uses an MPU6050 IMU to sense the Y-axis tilt and computes a PWM response using a PID controller.
- **Safety:** Includes a "Kill-Switch" that automatically stops motors if the tilt exceeds 35 degrees (to prevent high-speed collisions or motor burnout).
- **Status:** Fully tuned with parameters: `Kp: 70.0`, `Ki: 0.5`, `Kd: 4.5`.

### ⚖️ 2. Calibration (`assembled_testing/`)

**File:** `target_trim_finder.ino`  
Used to find the physical "sweet spot" or equilibrium point of the robot.

- **Function:** Displays raw and corrected angles in the Serial Monitor.
- **Usage:** Helps identify the `targetAngle` needed for the production code by finding the orientation where the robot remains naturally upright.

### 🛠️ 3. Bench Testing (`disasembled_testing/`)

**File:** `disasembled_testing.ino`  
A simplified script designed for testing components before final assembly.

- **Function:** Tests basic IMU readings and motor direction.
- **Logic:** A simple bang-bang control (forward/backward based on tilt) to ensure motors and sensors are wired correctly and responding as expected.

---

## 🔧 Hardware Configuration

| Component         | Pin / Channel |
| :---------------- | :------------ |
| **IMU (MPU6050)** | I2C (SDA/SCL) |
| **Motor ENA**     | Pin 10 (PWM)  |
| **Motor IN1**     | Pin 6         |
| **Motor IN2**     | Pin 7         |
| **Status LED**    | Pin 13        |

---

## 📈 Debugging & Visualization

The production code is optimized for the **Arduino Serial Plotter**. It outputs three main streams:

1.  `Angle`: The current tilt of the robot.
2.  `PID`: The computed effort from the controller (scaled).
3.  `PWM`: The actual power being sent to the motors (scaled).

---

## 📓 Technical Note

Unlike the ROS2 simulation which uses a high-level control stack, this implementation relies on a lightweight **Arduino PID loop** (`115200 baud`) to minimize latency, ensuring real-time stability on physical hardware.
