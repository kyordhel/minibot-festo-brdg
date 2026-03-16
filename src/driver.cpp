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


void scan_callback(const sensor_msgs::msg::LaserScan::SharedPtr msg){/*
	# Single scan from a planar laser range-finder
#
# If you have another ranging device with different behavior (e.g. a sonar
# array), please find or create a different message, since applications
# will make fairly laser-specific assumptions about this data

Header header            # timestamp in the header is the acquisition time of
                         # the first ray in the scan.
                         #
                         # in frame frame_id, angles are measured around
                         # the positive Z axis (counterclockwise, if Z is up)
                         # with zero angle being forward along the x axis

float32 angle_min        # start angle of the scan [rad]
float32 angle_max        # end angle of the scan [rad]
float32 angle_increment  # angular distance between measurements [rad]

float32 time_increment   # time between measurements [seconds] - if your scanner
                         # is moving, this will be used in interpolating position
                         # of 3d points
float32 scan_time        # time between scans [seconds]

float32 range_min        # minimum range value [m]
float32 range_max        # maximum range value [m]

float32[] ranges         # range data [m] (Note: values < range_min or > range_max should be discarded)
float32[] intensities    # intensity data [device-specific units].  If your
                         # device does not provide intensities, please leave
                         # the array empty.
*/


	size_t nr = msg->ranges.size();

}

}; // End namespace