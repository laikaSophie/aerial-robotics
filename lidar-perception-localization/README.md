# LiDAR Perception and Localization

ROS 2 Humble pipeline for 2D LiDAR data acquisition and Point-to-Line Iterative Closest Point (PL-ICP) scan-matching odometry, developed during a research stay at the **Autonomous Vehicles Department (SANAS)** of **CINVESTAV-IPN** under the technical supervision of Dr. Cristian Reyes.

This subsystem is independent from `multirotor-control-simulation/` and is maintained in its own workspace.

---

## Overview

This module implements:

1. **Automated LiDAR Startup & Port Persistence:** Reliable serial device naming (`udev`) and service management (`systemd`) in ROS 2 Humble for an RPLiDAR sensor, paired with a Python data-acquisition node (`LiDAR_datos.py`) operating stably at ~10 Hz.
2. **2D Scan-Matching Odometry (PL-ICP):** Pose estimation using the **Canonical Scan Matcher (`csm`)** library—implementing Andrea Censi's (2008) *An ICP variant using a point-to-line metric* as maintained by Alex Karavaev—integrated into ROS 2 via `ros2_laser_scan_matcher` to publish `nav_msgs/Odometry` and `tf2` transforms at ~10 Hz.

---

## Hardware Startup & Port Persistence (`udev` + `systemd`)

An initial approach using `robot_upstart` showed limitations when physically disconnecting and reconnecting the LiDAR, failing to reliably recover serial port communication. To solve this, device management was separated from ROS 2 service execution using native Linux and ROS 2 tools:

* **`udev` rule:** Automatically identifies the USB LiDAR device, sets permissions, and creates a persistent symbolic link at `/dev/rplidar` so port naming does not shift across reconnections.
* **`systemd` service (`rplidar.service`):** Manages automatic startup on boot and automatic restart on failure via drop-in/recovery settings, invoking the corresponding ROS 2 launch file.
* **ROS 2 `launch`:** Coordinates the official LiDAR driver node and data-processing workflow.
* **Python node (`LiDAR_datos.py`):** Handles sensor data acquisition and logging, verified with stable topic publication at ~10 Hz.

---

## Odometry Architecture (`csm` + `ros2_laser_scan_matcher`)

The odometry pipeline is split into the mathematical scan-matching library (`csm/`) and its ROS 2 wrapper (`ros2_laser_scan_matcher/`).

### 1. Canonical Scan Matcher (`csm/`)

Implements PL-ICP alignment between consecutive 2D LiDAR scans using polar-to-cartesian transformations $(r, \theta) \to (x, y)$ and the `LDP` (*Laser Data Pointer*) data structure:

* **`cmake/`:** Build configuration, external library checks, and version verification.
* **`csm/`:** Core CSM routines (`laser_data`, `clustering`, `orientation`, `sm_options`, `logging`, `csm_all`).
  * `laser_data.cpp`: Allocates and frees `LDP` structures (`ld_alloc_new()`, `ld_alloc()`, `ld_free()`, `ld_dealloc()`), computes Cartesian and global/world coordinates (`ld_compute_cartesian()`, `ld_compute_world_coords()`), and validates scan fields and correspondences (`ld_valid_fields()`, `ld_num_valid_correspondences()`).
  * `clustering.cpp`: Groups consecutive LiDAR rays into surface clusters (`ld_simple_clustering()`) based on distance continuity thresholds.
  * `orientation.cpp`: Finds intra-cluster neighbors (`find_neighbours()`), estimates local surface orientation and uncertainty via matrix fitting (`filter_orientation()`), and populates `alpha` and `cov0_alpha` (`ld_compute_orientation()`).
* **`egsl/`:** Embedded GNU Scientific Library routines for matrix/vector operations and optimization.
* **`gpc/`:** Geometric Polar Coordinates representation and point-to-line optimization (`gpc_solve()`).
* **`icp/`:** Iterative alignment and uncertainty estimation.
  * `icp.cpp`: Entry point (`sm_icp()`) validating inputs (`ld_valid_fields()`, `ld_invalid_if_outside()`), converting polar to Cartesian points, running clustering and local orientation estimation, invoking `icp_loop()`, handling resets on high error, and computing pose covariance (`compute_covariance_exact()`).
  * `icp_loop.cpp`: Runs iterative alignment until convergence or max iterations—transforming current scan points (`ld_compute_world_coords()`), matching points (`find_correspondences()`, `find_correspondences_tricks()`), trimming outliers (`kill_outliers_double()`, `kill_outliers_trim()`), avoiding correspondence loops (`ld_corr_hash()`), and updating relative motion (`compute_next_estimate()`).
  * `icp_covariance.cpp`: Computes pose covariance (`cov0_x`) and sensitivity matrices (`dx_dy1`, `dx_dy2`) from second-order cost derivatives and Hessian inversion using `compute_covariance_exact()`, `compute_C_k()`, and `dC_drho()`.
* **`options/`:** Algorithm parameters such as motion bounds, iteration limits, and convergence criteria.

### 2. ROS 2 Integration (`ros2_laser_scan_matcher/`)

Bridges `/scan` messages with CSM and publishes odometry and TF frames:

* **`include/laser_scan_matcher.h`:** Declares the `LaserScanMatcher` class, LiDAR data handling, `LDP` conversion, relative pose estimation, and odometry/TF publication.
* **`src/laser_scan_matcher.cpp`:**
  * Initializes ICP and frame parameters (`map`, `odom`, `base_link`, `laser`) via `add_parameter()`.
  * Processes incoming `/scan` callbacks (`scanCallback()`), caches trigonometric angle tables on the first scan (`createCache()`), looks up static `base_link -> laser` transforms via `tf2` (`getBaseToLaserTf()`), and converts scans into `LDP` (`laserScanToLDP()`).
  * Runs scan matching (`processScan()`) with previous scan (`laser_ref`), current scan (`laser_sens`), and initial guess (`first_guess`) via `sm_icp()`, transforms delta pose into the vehicle frame, and accumulates global pose (`f2b_`).
  * Selects new reference scans (`newKeyframeNeeded()`) when linear or angular displacement exceeds `kf_dist_linear` or `kf_dist_angular`.
  * Publishes `nav_msgs/Odometry` and broadcasts `odom -> base_link` using `tf2_ros` (`publish_tf`).
* **`launch/start_matcher.launch`:** Launches `laser_scan_matcher` with drone/LiDAR parameters, simulation time settings, and odometry/TF publishing.

---

## Workspace Structure

```text
lidar-perception-localization/
├── csm/                        # Canonical Scan Matcher (PL-ICP, egsl, gpc, icp, options)
├── ros2_laser_scan_matcher/    # ROS 2 wrapper (laser_scan_matcher.h/.cpp, launch/start_matcher.launch)
└── ...                         # Launch files, LiDAR_datos.py, and udev / systemd configuration notes
```

## Building and Running

Ensure ROS 2 Humble and required packages (colcon, tf2_ros, nav_msgs, sensor_msgs, etc.) are installed.

Build from lidar-perception-localization/:
```bash
colcon build
source install/setup.bash
```

For physical RPLiDAR operation, confirm the /dev/rplidar udev rule and rplidar.service unit status. For Gazebo simulation tests, launch the matcher with simulation time enabled and /scan published by the simulated LiDAR.

## Simulation Validation & Results

Validated in Gazebo on a LiDAR-equipped drone model at ~10 Hz by comparing estimated XY odometry against simulator ground truth across test displacements.

**Initial Simulation & LiDAR Scan:**

![Initial Drone Pose in Gazebo](../docs/assets/LiDAR_Inicial.png)
![Initial 2D LiDAR Scan for Odometry](../docs/assets/Odometria_Inicial.png)

| Test | Ground Truth (X, Y, Z) [m] | Estimated (X, Y, Z) [m] | XY Error [m] |
| :---: | :---: | :---: | :---: |
| 1 | (0.0000, 0.0000, 0.7000) | (-1.0375e-15, -1.3010e-18, 0.0) | 0.0000 |
| 2 | (0.3000, 0.1000, 0.7000) | (0.2932, 0.0970, 0.0) | 0.0074 |
| 3 | (0.3000, 0.2000, 0.7000) | (0.2955, 0.1970, 0.0) | 0.0054 |
| 4 | (4.4000, -1.5000, 0.7000) | (4.3854, -1.4886, 0.0) | 0.0185 |

The estimated trajectory tracks vehicle motion consistently with sub-2 cm XY errors across the tested displacements and a steady ~10 Hz update rate.

**Final Simulation Pose:**

![Final Vehicle Position After Test Trajectory](../docs/assets/final.png)

---

## Licensing Notes

* The Canonical Scan Matcher (`csm`) component includes a GNU Lesser General Public License v3 (LGPL v3) notice.
* Verify individual package and file license headers before reusing or redistributing any code.