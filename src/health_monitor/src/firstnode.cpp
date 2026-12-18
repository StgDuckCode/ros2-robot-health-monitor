#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"


class firstnode : public rclcpp::Node {
public:
    firstnode () : Node("firstnode"){
      scan_sub_ = this->create_subscription<sensor_msgs::msg::LaserScan>(
        "/scan", 
        10, 
        std::bind(&firstnode::call_scan, this, std::placeholders::_1)
        );
    };

private:
    void call_scan(sensor_msgs::msg::LaserScan::SharedPtr scan){
      RCLCPP_INFO(this->get_logger(), "Got Scan buddy (%zu ranges)", scan->ranges.size());
    }
  rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr scan_sub_; // declares variable, compiler sees who class before moving onto function so can be put at the bottom.
}; 

int main(int argc ,char* argv[]){
  rclcpp::init(argc, argv);
  auto node = std::make_shared<firstnode>();
  rclcpp::spin(node);
  rclcpp::shutdown();
return 0;
}

//ros2 launch turtlebot4_ignition_bringup turtlebot4_ignition.launch.pys