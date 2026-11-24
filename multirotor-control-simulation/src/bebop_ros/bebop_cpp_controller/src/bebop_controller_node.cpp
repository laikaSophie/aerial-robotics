#include <chrono>
#include <cmath>
#include <algorithm>
#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "geometry_msgs/msg/pose.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "std_msgs/msg/bool.hpp"
#include "std_msgs/msg/int32.hpp"
#include "actuator_msgs/msg/actuators.hpp"

#include "cuadri_quaternion_PD/cuadri_quaternion_PD.h"
#include "cuadri_quaternion_PD/cuadri_quaternion_PD_initialize.h"
#include "cuadri_quaternion_PD/cuadri_quaternion_PD_terminate.h"
#include "Control_Masa_variable.h"
#include "Control_Masa_variable_initialize.h"
#include "Control_Masa_variable_terminate.h"
#include "Control_Geometrico.h"
#include "Control_Geometrico_initialize.h"
#include "Control_Geometrico_terminate.h"
#include "geometricoH1.h"

using namespace std::chrono_literals;

class ControllerNode : public rclcpp::Node {
public:
  ControllerNode() : Node("bebop_controller_node"), enable_(false), has_odom_(false) {
    cuadri_quaternion_PD_initialize();
    Control_Masa_variable_initialize();
    Control_Geometrico_initialize();
    controller_type_ = declare_parameter<std::string>("controller_type", "pd");

    adaptive_mass_ = declare_parameter<double>("adaptive_mass_initial", 5.0);
    geometric_mass_ = declare_parameter<double>("geometric_mass_initial", 5.0);

    // Validar la masa inicial del controlador de masa variable
    if (!std::isfinite(adaptive_mass_) || adaptive_mass_ < 4.0) {
      adaptive_mass_ = 5.0;
    }

    // Validar la masa inicial del controlador geométrico
    if (!std::isfinite(geometric_mass_) ||
        geometric_mass_ < 1.0 || geometric_mass_ > 10.0) {
      geometric_mass_ = 5.0;
    }

    // Validar el controlador seleccionado
    if (controller_type_ != "pd" &&
        controller_type_ != "masa_variable" &&
        controller_type_ != "geometrico" &&
        controller_type_ != "geometricoH1") {
      RCLCPP_WARN(get_logger(), "controller_type desconocido; usando pd");
      controller_type_ = "pd";
    }

    RCLCPP_INFO(get_logger(), "Controlador: %s", controller_type_.c_str());

    p_d_[0] = 0.0;
    p_d_[1] = 0.0;
    p_d_[2] = 1.0;

    motor_pub_ = create_publisher<actuator_msgs::msg::Actuators>("/bebop1/command/motor_speed", 10);
    enable_pub_ = create_publisher<std_msgs::msg::Bool>("/bebop1/enable", 10);

    // Suscripción a la odometría en vez de a solo la pose
    odom_sub_ = create_subscription<nav_msgs::msg::Odometry>(
      "/bebop1/odometry", 10, [this](const nav_msgs::msg::Odometry::SharedPtr msg) {
        odom_ = *msg;
        has_odom_ = true;
      });
    
      
    pos_sub_ = create_subscription<geometry_msgs::msg::Pose>(
      "/bebop1/pose", 10, [this](const geometry_msgs::msg::Pose::SharedPtr msg) {
        pose_ = *msg;
        has_pose_ = true;
      });

    goal_sub_ = create_subscription<geometry_msgs::msg::Pose>(
      "/goal", 10, [this](const geometry_msgs::msg::Pose::SharedPtr msg) {
        // El controlador siempre obedece a /goal ciegamente
        p_d_[0] = msg->position.x;
        p_d_[1] = msg->position.y;
        p_d_[2] = msg->position.z;
      });

    goal_vel_sub_ = create_subscription<geometry_msgs::msg::Twist>(
      "/goal_vel", 10, [this](const geometry_msgs::msg::Twist::SharedPtr msg) {
        v_d_[0] = msg->linear.x;
        v_d_[1] = msg->linear.y;
        v_d_[2] = msg->linear.z;
      });

    goal_acc_sub_ = create_subscription<geometry_msgs::msg::Twist>(
      "/goal_acc", 10, [this](const geometry_msgs::msg::Twist::SharedPtr msg) {
        a_d_[0] = msg->linear.x;
        a_d_[1] = msg->linear.y;
        a_d_[2] = msg->linear.z;
      });

    state_sub_ = create_subscription<std_msgs::msg::Int32>(
      "/state", 10, [this](const std_msgs::msg::Int32::SharedPtr msg) {
        current_state_ = msg->data;
        enable_ = (msg->data == 1 || msg->data == 2 || msg->data == 3);
        std_msgs::msg::Bool en_msg;
        en_msg.data = enable_;
        enable_pub_->publish(en_msg);
      });

    timer_ = create_wall_timer(10ms, std::bind(&ControllerNode::loop, this));
  }

  ~ControllerNode() {
    cuadri_quaternion_PD_terminate();
    Control_Masa_variable_terminate();
    Control_Geometrico_terminate();
  }

private:
geometry_msgs::msg::Pose pose_;
  bool has_pose_{false};
  rclcpp::Subscription<geometry_msgs::msg::Pose>::SharedPtr pos_sub_;

  void loop() {
    if (!enable_ || !has_odom_ || !has_pose_) {
      const auto now = std::chrono::steady_clock::now();

      last_adaptive_time_ = now;
      last_geometric_time_ = now;

      actuator_msgs::msg::Actuators stop;
      stop.velocity = {0.0, 0.0, 0.0, 0.0};
      motor_pub_->publish(stop);
      return;
    }
    double p[3] = {
      pose_.position.x,
      pose_.position.y,
      pose_.position.z
    };
    double q[4] = {
    pose_.orientation.w,
    pose_.orientation.x,
    pose_.orientation.y,
    pose_.orientation.z
};
// Velocidad lineal medida en el marco del cuerpo
double v_body[3] = {
    odom_.twist.twist.linear.x,
    odom_.twist.twist.linear.y,
    odom_.twist.twist.linear.z
};

// Cuaternion de orientacion: [w, x, y, z]
const double qw = q[0];
const double qx = q[1];
const double qy = q[2];
const double qz = q[3];

// Matriz de rotacion del cuerpo al marco global
const double R00 = 1.0 - 2.0 * (qy*qy + qz*qz);
const double R01 = 2.0 * (qx*qy - qz*qw);
const double R02 = 2.0 * (qx*qz + qy*qw);

const double R10 = 2.0 * (qx*qy + qz*qw);
const double R11 = 1.0 - 2.0 * (qx*qx + qz*qz);
const double R12 = 2.0 * (qy*qz - qx*qw);

const double R20 = 2.0 * (qx*qz - qy*qw);
const double R21 = 2.0 * (qy*qz + qx*qw);
const double R22 = 1.0 - 2.0 * (qx*qx + qy*qy);

// Velocidad lineal en el marco global
double v[3] = {
    R00*v_body[0] + R01*v_body[1] + R02*v_body[2],
    R10*v_body[0] + R11*v_body[1] + R12*v_body[2],
    R20*v_body[0] + R21*v_body[1] + R22*v_body[2]
};

// Velocidad angular: se conserva en el marco del cuerpo
double w[3] = {
    odom_.twist.twist.angular.x,
    odom_.twist.twist.angular.y,
    odom_.twist.twist.angular.z
};

    double F = 0.0;
    double tau[3] = {0.0, 0.0, 0.0};

    if (current_state_ == 3) {
      if (p[2] <= 0.10) {
        actuator_msgs::msg::Actuators stop;
        stop.velocity = {0.0, 0.0, 0.0, 0.0};
        motor_pub_->publish(stop);
        enable_ = false;
        return;
      }
    }
  if (!enable_) {
    adaptive_elapsed_ = 0.0;
}
    if (controller_type_ == "geometricoH1") {

      // Copia local: geometricoH1 normaliza el cuaternión internamente.
      double q_h1[4] = {q[0], q[1], q[2], q[3]};

      geometricoH1(
        p, v, q_h1, w,
        p_d_, v_d_, a_d_,
        true, &F, tau
      );

      RCLCPP_INFO_THROTTLE(
        get_logger(), *get_clock(), 1000,
        "GEOMETRICO H1 | z=%.3f zd=%.3f vz=%.3f vzd=%.3f F=%.3f",
        p[2], p_d_[2], v[2], v_d_[2], F
      );

    } else if (controller_type_ == "geometrico") {

      // Tiempo de integracion independiente
      const auto now = std::chrono::steady_clock::now();

      double dt = 0.01;

      if (last_geometric_time_.time_since_epoch().count() != 0) {
        dt = std::chrono::duration<double>(
          now - last_geometric_time_).count();
      }

      last_geometric_time_ = now;
      dt = std::clamp(dt, 0.001, 0.015);

      // Estado del controlador geometrico
      double x_geo[14] = {
        p[0], p[1], p[2],
        v[0], v[1], v[2],
        q[0], q[1], q[2], q[3],
        w[0], w[1], w[2],
        geometric_mass_
      };

      double u_geo[4] = {};
      double dm_geo = 0.0;
      double info_geo[17] = {};

      // Ejecutar controlador geometrico
      Control_Geometrico(
        x_geo,
        p_d_,
        v_d_,
        a_d_,
        u_geo,
        &dm_geo,
        info_geo
      );

      // Fuerza y momentos
      F = u_geo[0];
      std::copy(u_geo + 1, u_geo + 4, tau);

      // Actualizar masa estimada
      const double dm_aplicado =
        (current_state_ == 3 || !std::isfinite(dm_geo))
        ? 0.0 : dm_geo;

      geometric_mass_ = std::clamp(
        geometric_mass_ + dt * dm_aplicado,
        1.0, 10.0
      );

      RCLCPP_INFO_THROTTLE(
        get_logger(), *get_clock(), 200,
        "GEOMETRICO | masa=%.4f kg | dm=%.5f | "
        "epz=%.4f | evz=%.4f | Psi=%.5f",
        geometric_mass_,
        dm_geo,
        info_geo[2],
        info_geo[5],
        info_geo[12]
      );

    } else if (controller_type_ == "masa_variable") {

      const auto now = std::chrono::steady_clock::now();
      double dt = 0.01;

      if (last_adaptive_time_.time_since_epoch().count() != 0) {
        dt = std::chrono::duration<double>(
          now - last_adaptive_time_).count();
      }

      last_adaptive_time_ = now;
      dt = std::clamp(dt, 0.001, 0.015);
      adaptive_elapsed_ += dt;

      double x[14] = {
        p[0], p[1], p[2],
        v[0], v[1], v[2],
        q[0], q[1], q[2], q[3],
        w[0], w[1], w[2],
        adaptive_mass_
      };

      double dx_state[14] = {};
      struct0_T ctrl{};

      Control_Masa_variable(
        adaptive_elapsed_,
        x,
        p_d_,
        v_d_,
        a_d_,
        dx_state,
        &ctrl
      );

      F = std::max(ctrl.T, 35.0);
      std::copy(ctrl.tau, ctrl.tau + 3, tau);

      const double dm_sat = std::clamp(dx_state[13], -0.5, 0.5);

      // Congelar adaptacion durante el aterrizaje
      const double dm_aplicado =
        (current_state_ == 3) ? 0.0 : dm_sat;

      adaptive_mass_ = std::clamp(
        adaptive_mass_ + dt * dm_aplicado,
        3.5, 7.5
      );

      RCLCPP_INFO_THROTTLE(
        this->get_logger(), *this->get_clock(), 200,
        "Masa: %.4f kg | dm_raw: %.4f | dm_aplicado: %.4f",
        adaptive_mass_, dx_state[13], dm_aplicado
      );

      RCLCPP_INFO_THROTTLE(
        get_logger(), *get_clock(), 1000,
        "z=%.3f zd=%.3f vz_global=%.3f vzd=%.3f "
        "evz=%.3f ez=%.3f mhat=%.3f dm=%.3f",
        p[2], p_d_[2],
        v[2], v_d_[2], v[2] - v_d_[2],
        p[2] - p_d_[2],
        adaptive_mass_, dx_state[13]
      );

    } else {

      // Controlador PD original
      cuadri_quaternion_PD(p, v, q, w, p_d_, &F, tau);

    }

    // Reducción gradual de empuje durante LANDING
    // Reducción independiente de fuerza y momentos durante LANDING
  if (current_state_ == 3) {
      const double z_inicio = 0.40;
      const double z_corte = 0.10;
      // Progreso del aterrizaje: 1.0 arriba, 0.0 abajo
      const double progreso = std::clamp(
          (p[2] - z_corte) / (z_inicio - z_corte),
          0.0,
          1.0
      );
      // Factor de fuerza: 100% -> 50%
      const double factor_F = 0.50 + 0.50 * progreso;
      // Factor de momentos: 100% -> 50%
      const double factor_tau = 0.70 + 0.30 * progreso;
      F *= factor_F;
      for (int i = 0; i < 3; ++i) {
          tau[i] *= factor_tau;
      }
  }

    const double km = 7.791e-05;
    const double kt = 0.025;
    const double dx = 0.25;
    const double dy = 0.25;
    
    double w0_sq = (F / (4.0 * km)) - (tau[0] / (4.0 * dy * km)) + (tau[1] / (4.0 * dx * km)) + (tau[2] / (4.0 * kt * km));
    double w1_sq = (F / (4.0 * km)) + (tau[0] / (4.0 * dy * km)) + (tau[1] / (4.0 * dx * km)) - (tau[2] / (4.0 * kt * km));
    double w2_sq = (F / (4.0 * km)) - (tau[0] / (4.0 * dy * km)) - (tau[1] / (4.0 * dx * km)) - (tau[2] / (4.0 * kt * km));
    double w3_sq = (F / (4.0 * km)) + (tau[0] / (4.0 * dy * km)) - (tau[1] / (4.0 * dx * km)) + (tau[2] / (4.0 * kt * km));    
    
    actuator_msgs::msg::Actuators out;
    out.velocity = {
      std::clamp(std::sqrt(std::max(0.0, w0_sq)), 0.0, 628.0),
      std::clamp(std::sqrt(std::max(0.0, w1_sq)), 0.0, 628.0),
      std::clamp(std::sqrt(std::max(0.0, w2_sq)), 0.0, 628.0),
      std::clamp(std::sqrt(std::max(0.0, w3_sq)), 0.0, 628.0)
    };
    motor_pub_->publish(out);
    const double mass_estimate =
    (controller_type_ == "geometrico") ? geometric_mass_ : adaptive_mass_;
    RCLCPP_INFO_THROTTLE(get_logger(), *get_clock(), 300,
      "REF v=[%.3f %.3f %.3f] vd=[%.3f %.3f %.3f] ad=[%.3f %.3f %.3f]",
      v[0], v[1], v[2], v_d_[0], v_d_[1], v_d_[2], a_d_[0], a_d_[1], a_d_[2]);
    RCLCPP_INFO_THROTTLE(
      get_logger(), *get_clock(), 300,
      "CONTROL z=%.3f zd=%.3f vzG=%.4f evz=%.4f "
      "F=%.3f mhat=%.3f motors=[%.1f, %.1f, %.1f, %.1f]",
      p[2],
      p_d_[2],
      v[2],
      v[2] - v_d_[2],
      F,
      mass_estimate,
      out.velocity[0],
      out.velocity[1],
      out.velocity[2],
      out.velocity[3]);
    RCLCPP_INFO_THROTTLE(
      get_logger(), *get_clock(), 300,
      "DIAG tau=[%.4f %.4f %.4f] "
      "q=[%.4f %.4f %.4f %.4f] "
      "w=[%.4f %.4f %.4f] "
      "p=[%.3f %.3f %.3f] "
      "pd=[%.3f %.3f %.3f]",
      tau[0], tau[1], tau[2],
      q[0], q[1], q[2], q[3],
      w[0], w[1], w[2],
      p[0], p[1], p[2],
      p_d_[0], p_d_[1], p_d_[2]);
  }

  rclcpp::Publisher<actuator_msgs::msg::Actuators>::SharedPtr motor_pub_;
  rclcpp::Publisher<std_msgs::msg::Bool>::SharedPtr enable_pub_;
  rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_sub_;
  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr goal_vel_sub_;
  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr goal_acc_sub_;
  rclcpp::Subscription<geometry_msgs::msg::Pose>::SharedPtr goal_sub_;
  rclcpp::Subscription<std_msgs::msg::Int32>::SharedPtr state_sub_;
  rclcpp::TimerBase::SharedPtr timer_;

  nav_msgs::msg::Odometry odom_;
  std::string controller_type_{"pd"};
  double adaptive_mass_{4.0};
  double adaptive_elapsed_{0.0};
  std::chrono::steady_clock::time_point last_adaptive_time_{};
  double geometric_mass_{5.0};
  std::chrono::steady_clock::time_point last_geometric_time_{};
  double p_d_[3] = {0.0, 0.0, 1.0};
  double v_d_[3] = {0.0, 0.0, 0.0};
  double a_d_[3] = {0.0, 0.0, 0.0};

  bool enable_{false};
  bool has_odom_{false};

  int current_state_{0};
};

int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<ControllerNode>());
  rclcpp::shutdown();
  return 0;
}
