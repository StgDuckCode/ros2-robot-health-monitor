#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include <string>




class SensorMonitor {
public:
    SensorMonitor(std:: string topic, double min, double max) : topic(topic), min(min), max(max){}

    void on_message() {
        count_ = count_ +1 ;
    }
    int check() {
      if (count_ < min){
      result = 1;
      } else if (count_ > max) {
      result =  2;
      } else{
      result =  0;
      }
      count_ = 0;
      return result;
    }
    
private:
    
    std:: string topic;
    double measure, min, max;
    int count_ = 0;
    int result;
}; 

class firstnode : public rclcpp::Node {
public:
    firstnode () : Node("firstnode"),
      scan_("/scan", scan_min_, scan_max_),
      odom_("/odom", odom_min_, odom_max_)
      {
        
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
      
      scan_.on_message();
    }

    void call_odom(nav_msgs::msg::Odometry::SharedPtr odom_msg){
      
      odom_.on_message();
    }


    void on_timer (){
      int scan_result = scan_.check();
      int odom_result = odom_.check();

      if (scan_result == 1) {
        RCLCPP_ERROR(this->get_logger(), " ERROR: scan rate below min ");
        } else if (scan_result == 2) {
            RCLCPP_ERROR(this->get_logger(), " ERROR: scan rate above max ");
        
          } else {
            RCLCPP_INFO(this->get_logger()," OK scan rate ");
        }

      if (odom_result == 1) {
        RCLCPP_ERROR(this->get_logger(), " ERROR odom rate below min ");
        } else if (odom_result == 2) {
            RCLCPP_ERROR(this->get_logger(), " ERROR: odom rate above max ");
        
          } else {
            RCLCPP_INFO(this->get_logger()," OK odom rate ");
        }


    }
  rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr scan_sub_; // declares variable
  rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_sub_; 
  rclcpp::TimerBase::SharedPtr time_sub_ ; 

  double scan_min_ = 1/0.965;
  double scan_max_ = 1/0.225;

  double odom_min_ = 1.14;
  double odom_max_ = 4.33;

  SensorMonitor scan_;
  SensorMonitor odom_;
}; 

int main(int argc ,char* argv[]){
  rclcpp::init(argc, argv);
  auto node = std::make_shared<firstnode>();
  rclcpp::spin(node);
  rclcpp::shutdown();
return 0;
}

