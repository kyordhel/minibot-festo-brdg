#include "driver.h"

#include <cstdio>
#include <memory>
#include <cmath>
#include <mutex>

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


static std::shared_ptr<rclcpp::Node> nodePtr;
static rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr       cmdvel_pub;
static rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr      odom_sub;
static rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr  scan_sub;

static nav_msgs::msg::Odometry init_odom;
static nav_msgs::msg::Odometry curr_odom;

static DistSenReadPtr dsr_ptr_a;
static DistSenReadPtr dsr_ptr_b;


static bool stop;
static bool stopping;
static std::mutex mtx_odom;
static std::mutex mtx_dsr_ptr;

static 	avtuple_t distances[12] = {
		0*M_PI/6, -1,   1*M_PI/6, -1,   2*M_PI/6, -1,   3*M_PI/6, -1,
		4*M_PI/6, -1,   5*M_PI/6, -1,   6*M_PI/6, -1,   7*M_PI/6, -1,
		8*M_PI/6, -1,   9*M_PI/6, -1,  10*M_PI/6, -1,  11*M_PI/6, -1,
	};



static void odom_callback(const nav_msgs::msg::Odometry::SharedPtr msg);
static void scan_callback(const sensor_msgs::msg::LaserScan::SharedPtr msg);

static void reset_iodom();
static float estimate_ang();
static float estimate_dst();
static void estimate_dxdy(float& dx, float& dy);
static bool reached_ang(const float& ang, const float& err=0.18);
static bool reached_dst(const float& dst, const float& err=0.01);

static inline float sgn(const float& v);
// Snaps angle ∈ [0, 2π) to nearest multiple of π/6
static inline float snap_to_30deg(const float& angle);


void init(){
	if( nodePtr == nullptr ) return;
	stop     = false;
	stopping = false;

	dsr_ptr_a = std::make_shared<DistSenRead>(12);
	dsr_ptr_b = std::make_shared<DistSenRead>(12);
	for(size_t i = 0; i < 12; ++i){
		(*dsr_ptr_b)[i] = (*dsr_ptr_a)[i] = (avtuple_t){ (float)(i*M_PI/6), -1 };
	}

	nodePtr = std::make_shared<rclcpp::Node>("festo_bridge");

	cmdvel_pub = nodePtr->create_publisher<geometry_msgs::msg::Twist>("/base/cmd_vel", 10);

	odom_sub = nodePtr->create_subscription<nav_msgs::msg::Odometry>(
      "/base/odom", 10, &odom_callback);
	scan_sub = nodePtr->create_subscription<sensor_msgs::msg::LaserScan>(
      "/scan", 10, &scan_callback);
}

bool mv(const float& dist, const float& angle, float& dx, float& dy, float& dt){
	geometry_msgs::msg::Twist tw;
	stop = stopping = false;
	reset_iodom();

	// 1. Rotate
	tw.angular.z = 0.5 * sgn(angle);
	while( !stop && !stopping && !reached_ang(angle) ){
		cmdvel_pub->publish(tw);
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
	}

	// 2. Advance
	tw.angular.z = 0;
	tw.linear.x = 0.5 * sgn(dist);
	while( !stop && !stopping && !reached_dst(dist) ){
		cmdvel_pub->publish(tw);
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
	}
	return false;
}


static void reset_iodom(){
	std::lock_guard<std::mutex> guard(mtx_odom);
	init_odom = curr_odom;
}


static bool reached_ang(const float& ang, const float& err){
	float e = abs( estimate_ang() - ang);
	return e <= err;
}


static bool reached_dst(const float& dst, const float& err){
	float e = abs( estimate_dst() - dst);
	return e <= err;

}

static float estimate_ang(){
	float dx, dy, dz, dw;
	{ // Lock
		std::lock_guard<std::mutex> guard(mtx_odom);
		dx = curr_odom.pose.pose.orientation.x - init_odom.pose.pose.orientation.x;
		dy = curr_odom.pose.pose.orientation.y - init_odom.pose.pose.orientation.y;
		dz = curr_odom.pose.pose.orientation.z - init_odom.pose.pose.orientation.z;
		dw = curr_odom.pose.pose.orientation.w - init_odom.pose.pose.orientation.w;
	}
	return atan2(2*(dw*dz + dx*dy), 1-2*(dy*dy + dz*dz));
}


static float estimate_dst(){
	float dx, dy;
	estimate_dxdy(dx, dy);
	return sqrt(dx*dx + dy*dy);
}


static void estimate_dxdy(float& dx, float& dy){
	{ // Lock
		std::lock_guard<std::mutex> guard(mtx_odom);
		dx = curr_odom.pose.pose.position.x - init_odom.pose.pose.position.x;
		dy = curr_odom.pose.pose.position.y - init_odom.pose.pose.position.y;
	}
}




DistSenReadPtr readDistance(){
	std::lock_guard<std::mutex> guard(mtx_dsr_ptr);
	return dsr_ptr_a;
}


void odom_callback(const nav_msgs::msg::Odometry::SharedPtr msg){
	std::lock_guard<std::mutex> guard(mtx_odom);
	curr_odom = *msg;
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
	const float step = M_PI / 6.0;

	// Reset values:
	float dist_array[12];
	for(size_t i = 0; i < 12; ++i) dist_array[i] = 1e12f;

	size_t nr = msg->ranges.size();
	float curr_angle = msg->angle_min;
	int slot;
	for(size_t i = 0; i < nr; ++i, curr_angle+=msg->angle_increment){
		if( (msg->ranges[i] < msg->range_min) || (msg->ranges[i] > msg->range_max) )
			continue;
		slot = lround(curr_angle / step) % 12;
		if( dist_array[slot] > msg->ranges[i] )
			dist_array[slot] = msg->ranges[i];
	}

	for(size_t i = 0; i < 12; ++i){
		if( (dist_array[i] < msg->range_min) || (dist_array[i] > msg->range_max) )
			(*dsr_ptr_b)[i].value = -1;
		else
			(*dsr_ptr_b)[i].value = dist_array[i];
	}

	{ // Begin swap dsr_ptr_a and dsr_ptr_b
		std::lock_guard<std::mutex> guard(mtx_dsr_ptr);
		DistSenReadPtr tmp = dsr_ptr_a;
		dsr_ptr_a = dsr_ptr_b;
		dsr_ptr_b = tmp;
	} // End swap dsr_ptr_a and dsr_ptr_b

}

static inline
float snap_to_30deg(const float& angle) {
	const float step = M_PI / 6.0;
	float steps = angle / step;
	int nearest = (int)steps % 12;
	if (nearest < 0) nearest += 12;
	return nearest * step;
}

static inline float sgn(const float& v){
	return v < 0 ? -1 : 1;
}

}; // End namespace