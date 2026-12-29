#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include <string>
#include <vector>
#include "diagnostic_msgs/msg/diagnostic_array.hpp"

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
  double get_min() const { return min_; }
  double get_max() const { return max_; }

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

    diag_pub_ = this->create_publisher<diagnostic_msgs::msg::DiagnosticArray>("/diagnostics", 10);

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
  diagnostic_msgs::msg::DiagnosticArray array;      // the whole report
  array.header.stamp = this->now();                 // when the report was made

  for (auto & m : monitors_) {
    int rate = m.get_count();
    int result = m.check();
    double min = m.get_min();
    double max = m.get_max();

    diagnostic_msgs::msg::DiagnosticStatus status;  // one line per topic
    status.name = m.get_topic();                    // which component

    if (result == 0) {
      status.level = diagnostic_msgs::msg::DiagnosticStatus::OK;
      status.message = "rate OK";
    } else if (result == 1) {
      status.level = diagnostic_msgs::msg::DiagnosticStatus::ERROR;
      status.message = "rate too low";
    } else {
      status.level = diagnostic_msgs::msg::DiagnosticStatus::WARN;
      status.message = "rate too high";

    if (result != 0) {
    RCLCPP_WARN(this->get_logger(), "%s: %s (rate %d Hz, limits %.2f - %.2f)",
      m.get_topic().c_str(), status.message.c_str(), rate, min, max);
    }
    }

    // evidence: the actual number behind the verdict
    diagnostic_msgs::msg::KeyValue kv;
    kv.key = "rate_hz";
    kv.value = std::to_string(rate);

    diagnostic_msgs::msg::KeyValue kvmin;
    kvmin.key = "min_hz";
    kvmin.value = std::to_string(min);

    diagnostic_msgs::msg::KeyValue kvmax;
    kvmax.key = "max_hz";
    kvmax.value = std::to_string(max);

    status.values.push_back(kv);
    status.values.push_back(kvmin);
    status.values.push_back(kvmax);


    array.status.push_back(status);                 // add this topic to the report
  }

  diag_pub_->publish(array);                        // send the whole report once
}

  rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr scan_sub_;
  rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_sub_;
  rclcpp::Publisher<diagnostic_msgs::msg::DiagnosticArray>::SharedPtr diag_pub_;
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