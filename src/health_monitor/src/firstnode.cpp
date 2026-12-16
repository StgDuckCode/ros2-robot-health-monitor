#include "rclcpp/rclcpp.hpp"

class firstnode : public rclcpp::Node {
public:
    firstnode () : Node("firstnode"){
      RCLCPP_INFO(this->get_logger(), " Yo yo yo ");
    }
}; 

int main(int argc ,char* argv[]){
  rclcpp::init(argc, argv);
  auto node = std::make_shared<firstnode>();
  rclcpp::spin(node);
  rclcpp::shutdown();
return 0;
}
