#pragma once
#include <string>

class SensorMonitor
{
public:
  SensorMonitor(std::string topic, double min, double max)
  : topic_(topic), min_(min), max_(max) {}

  void on_message()
  {
    count_ = count_ + 1;
  }

  // 0 = OK, 1 = too low, 2 = too high. Resets the count.
  int check()
  {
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

  std::string get_topic() const {return topic_;}
  int get_count() const {return count_;}
  double get_min() const {return min_;}
  double get_max() const {return max_;}

private:
  std::string topic_;
  double min_, max_;
  int count_ = 0;
};
