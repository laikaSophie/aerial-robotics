# Aerial Robotics

This repository contains two independent robotics software projects developed as part of my research stay at the Autonomous Vehicles Department of the Center for Research and Advanced Studies of the National Polytechnic Institute (CINVESTAV-IPN).:

1. **Multirotor Control and Simulation**
2. **LiDAR Perception and Localization**

They are maintained in the same repository for organization and version control. They are independent subsystems and are not functionally integrated.

---

## 1. Multirotor Control and Simulation

Directory: `multirotor-control-simulation/`

A ROS 2 and Gazebo-based multirotor simulation environment, including:

- Drone model and simulation.
- Multirotor control algorithms.
- Trajectory generation and tracking.
- Wind simulation and visualization.
- ROS 2 nodes, launch files, and supporting packages.

## 2. LiDAR Perception and Localization

Directory: `lidar-perception-localization/`

A collection of ROS 2 packages and tools for LiDAR-based perception and localization, including:

- LiDAR sensor integration.
- Scan matching.
- CSM (Canonical Scan Matcher).
- Localization and visualization tools.
- Robot and sensor configuration.

---

## Repository Structure

```text
aerial-robotics/
├── README.md
├── .gitignore
├── multirotor-control-simulation/
└── lidar-perception-localization/
```

Each subsystem has its own source workspace and dependencies.

## Building

Build each subsystem independently from its respective directory.

For the multirotor project:

```bash
cd multirotor-control-simulation
colcon build
source install/setup.bash
```

For the LiDAR project:

```bash
cd lidar-perception-localization
colcon build
source install/setup.bash
```

Install the required ROS 2 dependencies before building each workspace.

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

The repository is being organized to preserve the source code and development history of both independent projects.
