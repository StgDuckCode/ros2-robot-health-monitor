#include <gtest/gtest.h>
#include "health_monitor/sensor_monitor.hpp"

TEST(SensorMonitorTest, OkWhenInRange) {
  SensorMonitor m("/scan", 8.0, 12.0);
  for (int i = 0; i < 10; i++) {
    m.on_message();
  }
  EXPECT_EQ(m.check(), 0);
}

TEST(SensorMonitorTest, Toolow) {
  SensorMonitor m("/scan", 8.0, 12.0);
  for (int i = 0; i < 7; i++) {
    m.on_message();
  }
  EXPECT_EQ(m.check(), 1);
}

TEST(SensorMonitorTest, TooHigh) {
  SensorMonitor m("/scan", 8.0, 12.0);
  for (int i = 0; i < 13; i++) {
    m.on_message();
  }
  EXPECT_EQ(m.check(), 2);
}


TEST(SensorMonitorTest, Nomessages) {
  SensorMonitor m("/scan", 8.0, 12.0);
  EXPECT_EQ(m.check(), 1);
}

TEST(SensorMonitorTest, Atmin) {
  SensorMonitor m("/scan", 8.0, 12.0);
  for (int i = 0; i < 8; i++) {
    m.on_message();
  }
  EXPECT_EQ(m.check(), 0);
}

TEST(SensorMonitorTest, Atmax) {
  SensorMonitor m("/scan", 8.0, 12.0);
  for (int i = 0; i < 12; i++) {
    m.on_message();
  }
  EXPECT_EQ(m.check(), 0);
}

TEST(SensorMonitorTest, Resetaftercheck) {
  SensorMonitor m("/scan", 8.0, 12.0);
  for (int i = 0; i < 10; i++) {
    m.on_message();
  }
  EXPECT_EQ(m.check(), 0);
  m.on_message();
  EXPECT_EQ(m.check(), 1);

}
