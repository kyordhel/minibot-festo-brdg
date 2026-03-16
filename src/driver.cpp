#include "driver.h"

#include <cstdio>
#include <memory>

#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <sensor_msgs/msg/laser_scan.hpp>
#include <nav_msgs/msg/odometry.hpp>

/*
Para el sensor.
Topic: /scan
Tipo de dato propio de ros: https://docs.ros.org/en/noetic/api/sensor_msgs/html/msg/LaserScan.html

Para movimiento de la base:
Topic: /base/cmd_vel
Tipo de dato: https://docs.ros.org/en/diamondback/api/geometry_msgs/html/msg/Twist.html

Topic: /base/odom
nav_msgs/msg/Odometry
Tipo de dato: https://docs.ros2.org/foxy/api/nav_msgs/msg/Odometry.html
*/

namespace festino::driver{

static
std::shared_ptr<rclcpp::Node> nodePtr;


// cmdvel_pub;
// odom_sub;
// scan_sub;

static void odom_callback(const nav_msgs::msg::Odometry::SharedPtr msg);
static void scan_callback(const sensor_msgs::msg::LaserScan::SharedPtr msg);


void init(){
	if( nodePtr == nullptr ) return;
	nodePtr = std::make_shared<rclcpp::Node>("festo_bridge");

	auto cmdvel_pub = nodePtr->create_publisher<geometry_msgs::msg::Twist>("/base/cmd_vel", 10);

	auto odom_sub = nodePtr->create_subscription<nav_msgs::msg::Odometry>(
      "/base/odom", 10, &odom_callback);
	auto scan_sub = nodePtr->create_subscription<sensor_msgs::msg::LaserScan>(
      "/scan", 10, &scan_callback);
}

bool mv(const float& dist, const float& angle, float& dx, float& dy, float& dt){
	return false;
}


DistSenReadPtr readDistance(){
	return nullptr;
}


void odom_callback(const nav_msgs::msg::Odometry::SharedPtr msg){
}


void scan_callback(const sensor_msgs::msg::LaserScan::SharedPtr msg){
}

}; // End namespace