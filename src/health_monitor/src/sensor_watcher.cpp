#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include <string>
#include <vector>

class SensorMonitor {
public:
  SensorMonitor(std::string topic, double min, double max)
  : topic_(topic), min_(min), max_(max) {}

  void on_message() {
    count_ = count_ + 1;
  }

  // 0 = OK, 1 = too low, 2 = too high. Resets the count.
  int check() {
    int result;
    if (count_ < min_) {
      result = 1;
    } else if (count_ > max_) {
      result = 2;
    } else {
      result = 0;
    }
    count_ = 0;
    return result;
  }

  std::string get_topic() const { return topic_; }
  int get_count() const { return count_; }

private:
  std::string topic_;
  double min_, max_;
  int count_ = 0;
};

class firstnode : public rclcpp::Node {
public:
  firstnode() : Node("firstnode") {

    this->declare_parameter("scan_min",1.814);
    this->declare_parameter("scan_max",3.368);
    this->declare_parameter("odom_min",1.47);
    this->declare_parameter("odom_max",3.00);

    double scan_min= this->get_parameter("scan_min").as_double();
    double scan_max= this->get_parameter("scan_max").as_double();
    double odom_min= this->get_parameter("odom_min").as_double();
    double odom_max= this->get_parameter("odom_max").as_double();


    // one monitor per topic, built directly inside the vector (no copies)
    monitors_.emplace_back("/scan", scan_min, scan_max);   // index 0
    monitors_.emplace_back("/odom", odom_min, odom_max);   // index 1

    scan_sub_ = this->create_subscription<sensor_msgs::msg::LaserScan>(
      "/scan", 10,
      std::bind(&firstnode::call_scan, this, std::placeholders::_1));

    odom_sub_ = this->create_subscription<nav_msgs::msg::Odometry>(
      "/odom", 10,
      std::bind(&firstnode::call_odom, this, std::placeholders::_1));

    timer_ = this->create_wall_timer(
      std::chrono::seconds(1),
      std::bind(&firstnode::on_timer, this));
  }

private:
  void call_scan(sensor_msgs::msg::LaserScan::SharedPtr /*msg*/) {
    monitors_[0].on_message();
  }

  void call_odom(nav_msgs::msg::Odometry::SharedPtr /*msg*/) {
    monitors_[1].on_message();
  }

  void on_timer() {
    for (auto & m : monitors_) {
      int rate = m.get_count();   // read BEFORE check() resets it
      int result = m.check();

      if (result == 1) {
        RCLCPP_ERROR(this->get_logger(), "ERROR: %s rate below min: %d Hz",
          m.get_topic().c_str(), rate);
      } else if (result == 2) {
        RCLCPP_ERROR(this->get_logger(), "ERROR: %s rate above max: %d Hz",
          m.get_topic().c_str(), rate);
      } else {
        RCLCPP_INFO(this->get_logger(), "OK: %s rate: %d Hz",
          m.get_topic().c_str(), rate);
      }
    }
  }

  rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr scan_sub_;
  rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_sub_;
  rclcpp::TimerBase::SharedPtr timer_;
  std::vector<SensorMonitor> monitors_;
};

int main(int argc, char * argv[]) {
  rclcpp::init(argc, argv);
  auto node = std::make_shared<firstnode>();
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}