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

      time_sub_ = this->create_wall_timer(
          std::chrono::seconds(1), 
          std::bind(&firstnode::on_timer, this)
          );

    }

private:
    void call_scan(sensor_msgs::msg::LaserScan::SharedPtr scan){
      count_ = count_ +1 ;
    }
    void on_timer (){
      if (count_< min_)
      {
        RCLCPP_ERROR(this->get_logger(), " ERROR: count below min (%d hz) ",count_) ;
      } else if (count_ > max_) {
        RCLCPP_ERROR(this->get_logger(), " ERROR: count above max (%d hz) ",count_) ;
      } else {
       RCLCPP_INFO(this->get_logger()," OK: count: %d hz) ", count_) ;
      }
      count_ = 0 ;
    }

  rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr scan_sub_; // declares variable
  rclcpp::TimerBase::SharedPtr time_sub_ ; 
  int count_ = 0;
  double min_ = 1/0.965;
  double max_ = 1/0.225;
}; 

int main(int argc ,char* argv[]){
  rclcpp::init(argc, argv);
  auto node = std::make_shared<firstnode>();
  rclcpp::spin(node);
  rclcpp::shutdown();
return 0;
}

//ros2 launch turtlebot4_ignition_bringup turtlebot4_ignition.launch.pys