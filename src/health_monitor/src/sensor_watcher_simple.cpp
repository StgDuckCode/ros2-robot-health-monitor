#include <iostream>
#include <string>
#include <vector>

void check_rate(std::string topic, double measure,double min, double max) {
if (measure < min){
std::cout << topic << " ERROR too low : " << measure << std::endl;
} else if (measure > max) {
std::cout << topic << " ERROR too high : " << measure << std::endl;
} else{
std::cout << topic << " OK : " << measure << std::endl;
}
}


class SensorMonitor {
public:
    SensorMonitor(std:: string topic, double min, double max) : topic(topic), min(min), max(max){}

    void on_message() {
        scan_count_ = scan_count_ +1 ;
    }
    void check() {
        check_rate(topic,scan_count_, min, max);
    }
    
private:
    
    std:: string topic;
    double min, max;
    int scan_count_ = 0;
}; 

int main(){

SensorMonitor s1("/scan",8.0,12.0) ;
SensorMonitor s2("/imu", 90.0, 110.0) ;
SensorMonitor s3("/odom",15.0,25.0) ;

std:: vector<SensorMonitor> monitors;
monitors.push_back(s1);
monitors.push_back(s2);
monitors.push_back(s3);

for (int i = 0; i < 14; i++){
    monitors[0].on_message();
}

for (int i = 0; i < 100; i++){
    monitors[1].on_message();
}

for (int i = 0; i < 65; i++){
    monitors[2].on_message();
}



for (auto& m : monitors) {
    m.check();
}

return 0;
}
