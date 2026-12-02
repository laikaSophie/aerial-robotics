# Multirotor Control and Simulation

ROS 2 and Gazebo simulation subsystem for multirotor flight control and trajectory tracking, developed during my research stay at the **Autonomous Vehicles Department (SANAS)** of **CINVESTAV-IPN** under the technical supervision of Dr. Cristian Reyes.

This module is self-contained and independent from `lidar-perception-localization/`.

---

## Overview

This subsystem implements and benchmarks three flight control strategies for trajectory tracking in Gazebo under nominal and disturbed conditions:

- **Quaternion PD Controller** (baseline reference)
- **Adaptive Passivity-Based Controller** (with online mass estimation)
- **Geometric Adaptive Controller** (formulated on $SO(3)$ with online mass adaptation)

Evaluations cover two environmental conditions—**no wind** and **wind disturbances**—along with payload-drop validation ($1\,\mathrm{kg}$) and integrated visualization in RViz2.

---

## Control Strategies

### 1. Quaternion PD Controller
Two-loop controller separating position and quaternion attitude regulation.

The position loop computes a reference acceleration with derivative damping:

$$\mathbf{a}_c = K_p(\mathbf{p}_d - \mathbf{p}) - K_v\mathbf{v}$$

with $K_p = \operatorname{diag}(4.2, 4.2, 7)$ and $K_v = \operatorname{diag}(4, 4, 4)$, computing thrust from vertical acceleration assuming a constant mass of $4.8\,\mathrm{kg}$[cite: 16].

The attitude loop uses quaternions to compute orientation error and control torques:

$$\boldsymbol{\tau} = K_R\mathbf{e}_q - K_\omega\boldsymbol{\omega}$$

with $K_R = \operatorname{diag}(6.481, 8.84, 6.134)$ and $K_\omega = \operatorname{diag}(1.03696, 1.4144, 0.98144)$.

### 2. Adaptive Passivity-Based Controller
Incorporates online mass estimation ($\hat{m}$) into the translational force law alongside quaternion attitude control.

With tracking errors $\mathbf{e}_p = \mathbf{p} - \mathbf{p}_d$ and $\mathbf{e}_v = \mathbf{v} - \mathbf{v}_d$:

$$\mathbf{F}_d = \hat{m}(\mathbf{a}_d + g\mathbf{e}_3) - K_p\mathbf{e}_p - D_v\mathbf{e}_v, \qquad \mathbf{e}_3 = [0, 0, 1]^T$$

Online mass adaptation is driven by combined position and velocity tracking errors:

$$\dot{\hat{m}} = -0.025\sum_{i=1}^{3}(e_{v_i} + e_{p_i})a_{\mathrm{ref},i}$$

Rotational control torques account for rigid-body gyroscopic terms, angular acceleration feedforward, attitude error, and velocity error:

$$\boldsymbol{\tau} = \boldsymbol{\omega}\times(J\boldsymbol{\omega}) + J\dot{\boldsymbol{\omega}}_d + K_R\mathbf{e}_q - D_\omega(\boldsymbol{\omega} - \boldsymbol{\omega}_d)$$

Final gains:
- **Translational:** $K_p = \operatorname{diag}(20, 20, 28.8)$, $D_v = \operatorname{diag}(16.2, 16.2, 20.9)$
- **Rotational:** $K_R = \operatorname{diag}(3.18, 4.33, 1.53)$, $D_\omega = \operatorname{diag}(0.82, 1.11, 0.55)$

#### Pseudocode — Adaptive Passivity-Based Controller

```text
Algorithm: Adaptive Passivity-Based Controller
Input:  Desired trajectory (p_d, v_d, a_d, ψ_d), current state (p, v, q, ω), mass estimate m_hat_k
Output: Thrust T, control torque τ, updated mass estimate m_hat_{k+1}

1: R ← rot(q),  e_p ← p - p_d,  e_v ← v - v_d
2: a_ref ← a_d + g e_3
3: F_d ← m_hat_k a_ref - K_p e_p - D_v e_v
4: b_3d ← F_d / ||F_d||,  b_2d ← (b_3d × b_1c) / ||b_3d × b_1c||,  b_1d ← b_2d × b_3d   [b_1c = [cos ψ_d, sin ψ_d, 0]^T]
5: R_d ← [b_1d  b_2d  b_3d],  q_d ← quat(R_d)                                          [Desired attitude]
6: R_d_dot ← (R_d^+ - R_d^-) / (2h)                                                    [Numerical derivative, R_d^± = R_d(t ± h)]
7: Ω_d ← vee( 1/2 (R_d^T R_d_dot - R_d_dot^T R_d) )
8: C ← R^T R_d,  ω_d ← C Ω_d                                                            [Express in body frame]
9: ω_d_dot ← -ω × ω_d + C Ω_d_dot
10: e_q ← vec( sgn_+[ normalize(q^{-1} ⊗ q_d) ] ),  e_ω ← ω - ω_d
11: T ← max( F_d^T R e_3, 0 )                                                           [Projection on current body z-axis]
12: τ ← ω × J ω + J ω_d_dot + K_R e_q - D_ω e_ω
13: m_hat_{k+1} ← m_hat_k - Δt γ_m (e_v + c e_p)^T a_ref                                 [Forward Euler update]
```


### 3. Geometric Adaptive Controller
Formulated directly on $SO(3)$ rotation matrices to avoid quaternion sign ambiguities.

Translational force and thrust projected onto the body $z$-axis:

$$\mathbf{e}_p = \mathbf{p} - \mathbf{p}_d, \qquad \mathbf{e}_v = \mathbf{v} - \mathbf{v}_d$$

$$\mathbf{F}_d = \hat{m}(\mathbf{a}_d + g\mathbf{e}_3) - K_p\mathbf{e}_p - D_v\mathbf{e}_v$$

$$T = \max\left(\mathbf{F}_d^T R\mathbf{e}_3, 0\right)$$

Geometric attitude error on $SO(3)$ using the vee map $(\cdot)^\vee$:

$$\mathbf{e}_R = \frac{1}{2}\left(R_d^T R - R^T R_d\right)^\vee$$

Mass adaptation law driven by velocity error and gravity-compensated reference acceleration:

$$\dot{\hat{m}} = -0.05\left[e_{v_x}a_{d_x} + e_{v_y}a_{d_y} + e_{v_z}(a_{d_z} + g)\right]$$

Gains:
* Translational: $K_p = \operatorname{diag}(25.92, 25.92, 77.44)$, $D_v = \operatorname{diag}(19.44, 19.44, 30.096)$
* Rotational: $K_R = \operatorname{diag}(3.35, 4.38, 1.60)$, $D_\omega = \operatorname{diag}(2.58, 3.38, 1.72)$

---

## Codebase Structure
The control logic is split between `bebop_control_algorithms` (algorithm implementations and generated routines) and `bebop_cpp_controller` (ROS 2 node integration and parameter configuration), alongside simulation and visualization packages:

```text
bebop_ros/
|
|-- bebop_control_algorithms/
|   |-- include/
|   |   |-- cuadri_quaternion_PD/
|   |   |-- Control_Geometrico/
|   |   |-- masa_variable_ros/
|   |
|   |-- src/
|   |   |-- cuadri_quaternion_PD.cpp
|   |   |-- Control_Geometrico/
|   |   |   |-- Control_Geometrico.cpp
|   |   |   |-- archivos auxiliares generados
|   |   |-- masa_variable_ros/
|   |       |-- Control_Masa_variable.c
|   |       |-- archivos auxiliares generados
|   |
|   |-- CMakeLists.txt
|   |-- package.xml
|
|-- bebop_cpp_controller/
    |-- src/
    |   |-- bebop_controller_node.cpp
    |-- controller.yaml
    |-- CMakeLists.txt
    |-- package.xml
```

## Simulation Setup & Visualization

Trajectories are evaluated in Gazebo under two environmental regimes:

* **No Wind:** Nominal trajectory tracking without external wind disturbances.
* **With Wind:** Gazebo wind disturbance with a nominal $1\,\mathrm{m/s}$ component along $Y$, plus sinusoidal variations and Gaussian noise in horizontal and vertical directions.

Tests also evaluate controller behavior before and after releasing a $1\,\mathrm{kg}$ payload. Visualization in RViz2 displays the 3D multirotor model, propeller rotation, reference and actual trajectories, payload, camera tracking, and wind velocity particles.

> **Gazebo & RViz2 Simulation Figure:**
> ![Gazebo Simulation](../docs/assets/Trayectoria_gazebo.png)
> ![RViz2 Simulation](../docs/assets/Viento_rviz.png)

---

## Experimental Results

### No Wind

| Metric | PD | Adaptive | Geometric |
| :--- | :---: | :---: | :---: |
| RMSE X (m) | 0.226 | **0.150** | 0.194 |
| RMSE Y (m) | 0.222 | **0.156** | 0.168 |
| RMSE Z (m) | 0.147 | **0.100** | 0.184 |
| RMSE de yaw (rad) | **0.0001** | 0.0006 | 0.0017 |
| RMSE 3D (m) | 0.350 | **0.239** | 0.316 |
| MAE 3D (m) | 0.298 | **0.202** | 0.283 |
| Percentil 95 (m) | 0.586 | **0.330** | 0.414 |
| Error máximo 3D (m) | **0.732** | 1.153 | 1.127[cite: 29] |

*Bold indicates the best value per metric.*

In no-wind runs, the passivity-based adaptive controller achieves the lowest average tracking error (3D RMSE and 3D MAE), while the PD controller achieves the lowest maximum 3D error and yaw RMSE.

> **No-Wind Trajectory & Tracking Error Plots:**
>
> ![3D Trajectory - No Wind](../docs/assets/trayectoria_3D_sin_viento.png)
> ![Tracking Errors - No Wind](../docs/assets/errores_control_sin_viento.png)

### With Wind

| Metric | PD | Adaptive | Geometric |
| :--- | :---: | :---: | :---: |
| RMSE X (m) | 0.572 | **0.272** | 0.351 |
| RMSE Y (m) | 0.582 | **0.577** | 0.614 |
| RMSE Z (m) | 0.181 | **0.094** | 0.168 |
| RMSE de yaw (rad) | **0.002** | 0.010 | 0.018 |
| RMSE 3D (m) | 0.836 | **0.644** | 0.727 |
| MAE 3D (m) | 0.686 | **0.606** | 0.675 |
| Percentil 95 (m) | 1.616 | **1.001** | 1.116 |
| Error máximo 3D (m) | 1.796 | **1.119** | 1.181 |

*Bold indicates the best value per metric.*

Under wind disturbances, the passivity-based adaptive controller maintains the lowest 3D RMSE ($0.644\,\mathrm{m}$ in table / $0.645\,\mathrm{m}$ in text summary), while the geometric adaptive controller shows the smallest relative 3D RMSE increase over its no-wind run ($130.2\%$, compared to $139.1\%$ for PD and $170.3\%$ for the passivity-based controller).

> **Wind Disturbance Trajectory & Tracking Error Plots:**
>
> ![3D Trajectory - With Wind](../docs/assets/trayectoria_3D_con_viento.png)
> ![Tracking Errors - With Wind](../docs/assets/errores_control_con_viento.png)

---
