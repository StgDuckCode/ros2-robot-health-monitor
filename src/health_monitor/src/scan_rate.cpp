#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"
#include "nav_msgs/msg/odometry.hpp"


class firstnode : public rclcpp::Node {
public:
    firstnode () : Node("firstnode"){
      scan_sub_ = this->create_subscription<sensor_msgs::msg::LaserScan>(
        "/scan", 
        10, 
        std::bind(&firstnode::call_scan, this, std::placeholders::_1)
        );

      odom_sub_ = this->create_subscription<nav_msgs::msg::Odometry>(
        "/odom", 
        10, 
        std::bind(&firstnode::call_odom, this, std::placeholders::_1)
        );

      time_sub_ = this->create_wall_timer(
          std::chrono::seconds(1), 
          std::bind(&firstnode::on_timer, this)
          );

    }

private:
    void call_scan(sensor_msgs::msg::LaserScan::SharedPtr scan_msg){
      scan_count_ = scan_count_ +1 ;
    }

    void call_odom(nav_msgs::msg::Odometry::SharedPtr odom_msg){
      odom_count_ = odom_count_ +1 ;
    }


    void on_timer (){
      if (scan_count_< scan_min_)
      {
        RCLCPP_ERROR(this->get_logger(), " ERROR: scan rate below min (%d hz) ",scan_count_) ;
      } else if (scan_count_ > scan_max_) {
        RCLCPP_ERROR(this->get_logger(), " ERROR: scan rate above max (%d hz) ",scan_count_) ;
      } else {
       RCLCPP_INFO(this->get_logger()," OK: scan rate: (%d hz) ", scan_count_) ;
      }
      scan_count_ = 0 ;

      if (odom_count_< odom_min_)
      {
        RCLCPP_ERROR(this->get_logger(), " ERROR: odom rate below min (%d hz) ",odom_count_) ;
      } else if (odom_count_ > odom_max_) {
        RCLCPP_ERROR(this->get_logger(), " ERROR: odom rate above max (%d hz) ",odom_count_) ;
      } else {
       RCLCPP_INFO(this->get_logger()," OK: odom rate: (%d hz) ", odom_count_) ;
      }
      odom_count_ = 0 ;
    }

  rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr scan_sub_; // declares variable
  rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_sub_; 
  rclcpp::TimerBase::SharedPtr time_sub_ ; 

  int scan_count_ = 0;
  int odom_count_ = 0;
  double scan_min_ = 1/0.965;
  double scan_max_ = 1/0.225;

  double odom_min_ = 1.14;
  double odom_max_ = 4.33;
}; 

int main(int argc ,char* argv[]){
  rclcpp::init(argc, argv);
  auto node = std::make_shared<firstnode>();
  rclcpp::spin(node);
  rclcpp::shutdown();
return 0;
}

//ros2 launch turtlebot4_ignition_bringup turtlebot4_ignition.launch.py