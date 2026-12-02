# Aerial Robotics

This repository gathers the software artifacts developed during my research stay at the **Autonomous Vehicles Department (SANAS)** of **CINVESTAV-IPN** (May–December 2026),  under the technical supervision of Dr. Cristian Reyes.

It contains two independent ROS 2 subsystems maintained in a single repository for version control and organization:

1. **Multirotor Control and Simulation** (`multirotor-control-simulation/`)
2. **LiDAR Perception and Localization** (`lidar-perception-localization/`)

These subsystems were developed and evaluated independently and are not coupled into a single autonomous flight stack.

## Key Highlights & Results

A concise overview of the main technical deliverables and validation results documented in the project.

### 1. CAD Modeling & Mass/Inertia Validation
- **Drone CAD Assembly:** Modeled structural carbon-fiber plates, propulsion assembly (NS $17 \times 5.8$ propellers, T-Motor MN5008 KV170), 7075 aluminum/brass gripper mechanism, and PETG mounts for Pixhawk, LiDAR, and GPS, reaching a total modeled mass of **1.610 kg**.
- **Analytical Inertia Verification:** Cross-checked CAD mass and inertia tensor estimates against a primitive-decomposition analytical model in Excel using the parallel axis theorem, achieving relative differences below **2.1%** across all principal axes.

| Inertia Axis | CAD Model ($\text{kg}\cdot\text{mm}^2$) | Analytical Model ($\text{kg}\cdot\text{mm}^2$) | Relative Error [%] |
| :--- | :---: | :---: | :---: |
| $I_{xx}$ | 68337.32 | 66966.00 | -2.00% |
| $I_{yy}$ | 89377.08 | 90819.83 | +1.61% |
| $I_{zz}$ | 63869.14 | 63845.18 | -0.04% |

`![Drone CAD Assembly](docs/assets/Dron.jpg)`

### 2. Flight Controllers & Trajectory Tracking (ROS 2 + Gazebo)
Evaluated three control strategies in Gazebo for trajectory tracking under **no-wind** and **wind disturbance** conditions (including payload-drop validation):

- **Quaternion PD Controller:** Baseline two-loop position and quaternion attitude controller.
- **Adaptive Passivity-Based Controller:** Incorporates online mass estimation ($\hat{m}$) and quaternion attitude regulation; achieved the lowest 3D RMSE in both nominal (**0.239 m**) and windy (**0.645 m**) runs.
- **Geometric Adaptive Controller:** Formulated on $SO(3)$ rotation matrices with mass adaptation; showed the smallest relative 3D RMSE percentage increase under wind (**+130.2%** vs. its no-wind baseline).

- `![3D Trajectories Simulation](docs/assets/Trayectoria_gazebo.png)`
- `![Tracking Errors Over Time](docs/assets/errores_control.png)`

#### Summary Metrics — No Wind

| Metric | PD | Adaptive (Passivity) | Geometric Adaptive |
| :--- | :---: | :---: | :---: |
| **3D RMSE [m]** | 0.350 | **0.239** | 0.316 |
| **3D MAE [m]** | 0.298 | **0.202** | 0.283 |
| **95th Percentile 3D [m]** | 0.586 | **0.330** | 0.414 |
| **Max 3D Error [m]** | **0.732** | 1.153 | 1.127 |
| **Yaw RMSE [rad]** | **0.0001** | 0.0006 | 0.0017 |

#### Summary Metrics — With Wind

| Metric | PD | Adaptive (Passivity) | Geometric Adaptive |
| :--- | :---: | :---: | :---: |
| **3D RMSE [m]** | 0.836 | **0.644** | 0.727 |
| **3D MAE [m]** | 0.686 | **0.606** | 0.675 |
| **95th Percentile 3D [m]** | 1.616 | **1.001** | 1.116 |
| **Max 3D Error [m]** | 1.796 | **1.119** | 1.181 |
| **Yaw RMSE [rad]** | **0.002** | 0.010 | 0.018 |

*Bold indicates the best value per metric. Per-axis RMSEs (X, Y, Z) and full run details are documented in `main.pdf` and the subsystem README.*

### 3. 2D LiDAR Odometry Evaluation (PL-ICP / CSM)
Integrated the Canonical Scan Matcher (`csm` / Point-to-Line ICP) via `ros2_laser_scan_matcher` in ROS 2 Humble and benchmarked estimated XY position against Gazebo ground truth across test displacements at ~10 Hz:

| Test | Ground Truth X, Y, Z [m] | Estimated X, Y, Z [m] | XY Error [m] |
| :---: | :---: | :---: | :---: |
| 1 | (0.7000, 0.0000, 0.0000) | (-1.0375e-15, -1.3010e-18, 0.0) | 0.0000 |
| 2 | (0.3000, 0.1000, 0.7000) | (0.0970, 0.2932, 0.0) | 0.0074 |
| 3 | (0.3000, 0.7000, 0.2000) | (0.2955, 0.1970, 0.0) | 0.0054 |
| 4 | (4.4000, -1.5000, 0.7000) | (4.3854, -1.4886, 0.0) | 0.0185 |


---

## Subsystems Overview

### 1. Multirotor Control and Simulation
- **Directory:** `multirotor-control-simulation/`
- **Focus:** Multirotor flight control and trajectory tracking in ROS 2 and Gazebo, including nominal (no-wind) scenarios, wind disturbances, and payload-drop tests (1 kg).
- **Controllers evaluated:** Quaternion-based PD controller, adaptive passivity-based controller, and geometric adaptive controller with adaptive mass estimation.
- **Key packages & tooling:** `bebop_control_algorithms` (C/C++, including MATLAB Coder-generated routines), `bebop_cpp_controller`, Gazebo, RViz2 visualization, and Python evaluation scripts.
- **Details:** See [`multirotor-control-simulation/README.md`](multirotor-control-simulation/README.md).

### 2. LiDAR Perception and Localization
- **Directory:** `lidar-perception-localization/`
- **Focus:** 2D LiDAR data acquisition and scan-matching odometry in ROS 2 Humble.
- **Key components:** Custom `udev` rule (`/dev/rplidar`) and `systemd` service (`rplidar.service`) for reliable startup/reconnection, `LiDAR_datos.py`, the Canonical Scan Matcher (`csm` / PL-ICP) library, and `ros2_laser_scan_matcher` for odometry and `tf2` publishing.
- **Details:** See [`lidar-perception-localization/README.md`](lidar-perception-localization/README.md).

---

## Building

Build each subsystem independently from its respective directory.

For the multirotor project:

```bash
cd multirotor-control-simulation
colcon build
source install/setup.bash
```

Launching maing simulation:
```bash
ros2 launch bebop_demo bebop1.launch.py
```

For the LiDAR project:

```bash
cd lidar-perception-localization
colcon build
source install/setup.bash
```

Install the required ROS 2 dependencies before building each workspace.

Refer to each subsystem's README.md for exact ROS 2 distribution, simulator version, launch commands, and configuration files.

---

## Licensing

This repository does not currently declare a single license covering all its contents.

Different components have different licensing conditions. In particular:

- The original `bebop_ros` project includes an Apache License 2.0 notice.
- The CSM component includes a GNU Lesser General Public License v3 notice.
- Some MATLAB Coder-generated files contain an Academic License notice that restricts their use and redistribution.
- Other packages and third-party dependencies may have their own licenses.

The applicable license and redistribution permissions must be checked at the component and file level. No blanket license is granted by this repository.

---

## Status

Organized to preserve the code, configuration files, and experimental workflow produced during the research stay. Additional documentation and experimental metrics are recorded in the corresponding activity report.