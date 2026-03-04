#include "hermes_control_base/hermes_control.hpp"
#include "pluginlib/class_list_macros.hpp"

namespace hermes_control_base {
CallbackReturn HermesControl::on_init(const hardware_interface::HardwareInfo & info) {
  if (hardware_interface::SystemInterface::on_init(info) != CallbackReturn::SUCCESS) return CallbackReturn::ERROR;
  hw_commands_.resize(info_.joints.size(), 0.0);
  hw_states_.resize(info_.joints.size(), 0.0);
  // Extract and initialize pins using hardware_parameters map
  return CallbackReturn::SUCCESS;
}

hardware_interface::return_type HermesControl::read(const rclcpp::Time &, const rclcpp::Duration &) {
  // Mirror commands to states for Open-Loop
  for (size_t i = 0; i < hw_states_.size(); i++) hw_states_[i] = hw_commands_[i];
  return hardware_interface::return_type::OK;
}

hardware_interface::return_type HermesControl::write(const rclcpp::Time &, const rclcpp::Duration &) {
  // Drive pins using hw_commands_[i]
  return hardware_interface::return_type::OK;
}
}
PLUGINLIB_EXPORT_CLASS(hermes_control_base::HermesControl, hardware_interface::SystemInterface)