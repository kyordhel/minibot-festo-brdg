#ifndef __MINIBOT_HAL_H__
#define __MINIBOT_HAL_H__
#pragma once

#include <memory>
#include <vector>

namespace minibot{

// const double PI     = 3.141592653589793115997963;
// const double PI_2   = 1.570796326794896557998982;
// const double PI_4   = 0.785398163397448278999491;
// const double TWO_PI = 6.283185307179586231995927;

class BatterySenRead;
typedef std::shared_ptr<BatterySenRead> BatterySenReadPtr;
class FloorSenRead;
typedef std::shared_ptr<FloorSenRead>   FloorSenReadPtr;
class LightSenRead;
typedef std::shared_ptr<LightSenRead>   LightSenReadPtr;
class DistSenRead;
typedef std::shared_ptr<DistSenRead>    DistSenReadPtr;

namespace client{
	class ReadAllReply;
	class ReadBatteryReply;
	class ReadFloorReply;
	class ReadLightReply;
	class ReadDistanceReply;
};

/**
 * Base struct for sensor measurement.
 * Packs the sensor angle and the read value
 * -1 is an invalid/null measurement
 */
struct __attribute__((__packed__)){
	float angle;
	float value;
} typedef avtuple_t;

/**
 * Floor measurement.
 * Packs the values of the four sensors from left to right
 * -1 is an invalid/null measurement
 */
struct{
	float data[4];
}typedef sfloorr_t;

/**
 * Light measurement.
 * Packs the values of the eight light sensors with their angles
 * -1 in either angle or value is an invalid/null measurement
 */
struct{
	avtuple_t data[8];
}typedef slightr_t;

/**
 * Battery measurement. Percentage ranges from 0 to 100.
 * -1 is an invalid/null measurement
 */
struct __attribute__((__packed__)){
	float  voltage;
	int8_t percentage;
}typedef sbatteryr_t;


/**
 * Measurement from the battery charge sensor
 */
class BatterySenRead{
public:
	BatterySenRead();
	BatterySenRead(const sbatteryr_t&);

public:
	/**
	 * Retrieves battery voltage in Volts
	 * @remark   A -1 represents a missread/error/disconnected
	 */
	float   getVoltage();
	/**
	 * Retrieves battery load in percentage in range [0, 100]
	 * @remark   A -1 represents a missread/error/disconnected
	 */
	int8_t  getPercentage();
	operator const sbatteryr_t() const;

public:
	friend class client::ReadAllReply;
	friend class client::ReadBatteryReply;

public:
	static BatterySenReadPtr fromPayload(const std::vector<char>& payload, size_t offset);

private:
	/**
	 * The sensor readings. Values are normalized within the [0,1]
	 * interval. Negative values indicate invalid measurements.
	 */
	sbatteryr_t reading;
};


/**
 * Measurement from the line detection sensors on the base of the robot
 * The base contains 4 sensors: left, front left, front right and right
 */
class FloorSenRead{
public:
	FloorSenRead();
	FloorSenRead(const float data[4]);
	FloorSenRead(const sfloorr_t& data);

public:
	float& operator [](int ix);
	float  operator [](int ix) const;
	operator const sfloorr_t() const;

public:
	friend class client::ReadAllReply;
	friend class client::ReadFloorReply;

public:
	static FloorSenReadPtr fromPayload(const std::vector<char>& payload, size_t offset);

private:
	/**
	 * The sensor readings. Values are normalized within the [0,1]
	 * interval. Negative values indicate invalid measurements.
	 */
	sfloorr_t readings;
};

/**
 * Measurement from the light sensing turret
 * The turret contains 8 light intensity detectors
 */
class LightSenRead{
public:
	LightSenRead();
	LightSenRead(const slightr_t data);
	LightSenRead(const std::vector<avtuple_t>& data);

public:
	avtuple_t& operator [](int ix);
	avtuple_t  operator [](int ix) const;
	operator const slightr_t() const;
	operator std::vector<avtuple_t>() const;

public:
	friend class client::ReadAllReply;
	friend class client::ReadLightReply;

public:
	static LightSenReadPtr fromPayload(const std::vector<char>& payload, size_t offset);

private:
	/**
	 * The sensor readings. Values are normalized within the [0,1]
	 * interval. Negative values indicate invalid measurements.
	 */
	slightr_t readings;
};


/**
 * Encapsulates measurements from the distance sensors for obstacle
 * avoidance. Sensors can be placed arbitrarily.
 */
class DistSenRead{
public:
	DistSenRead(uint16_t num_readings);
	DistSenRead(const avtuple_t* data, uint16_t nr);
	DistSenRead(const std::vector<avtuple_t>& data);

public:
	/**
	 * Gets the number of available measurements/readings
	 */
	uint16_t getNumReadings();

	/**
	 * Gets the array of angles of the sensors.
	 * Angles are positive and in the interval of [0, 2π).
	 * Negative values indicate invalid measurements.
	 */
	// std::shared_ptr<float[]> getAngles();
	std::vector<float> getAngles();
	/**
	 * Gets the array of readings/measurements reported by each
	 * of the sensors in meters. Positive values only.
	 * Negative values indicate invalid measurements.
	 */
	// std::shared_ptr<float[]> getDistances();
	std::vector<float> getDistances();

	/**
	 * Gets the ix-th reading
	 * @param  ix Sensor index
	 * @param  sa Angle of the sensor
	 * @param  sv Value reported of the sensor
	 * @return    true if the measurement is valid, false otherwise
	 */
	bool getReading(uint8_t ix, float& sa, float& sv);


public:
	avtuple_t& operator [](int ix);
	avtuple_t  operator [](int ix) const;
	operator const avtuple_t*() const;
	operator std::vector<avtuple_t>() const;

public:
	friend class client::ReadAllReply;
	friend class client::ReadDistanceReply;

public:
	static DistSenReadPtr fromPayload(const std::vector<char>& payload, size_t offset);

private:
	void sort();

private:
	/**
	 * Number of measurements/readings
	 */
	uint16_t nr;
	/**
	 * The measurements.
	 * Angles are in radians in the [0, 2π) the interval.
	 * Distances (values) are in meters.
	 * Negative values indicate invalid measurements.
	 */
	std::vector<avtuple_t> readings;

};

} // end namespace


#endif // __MINIBOT_HAL_H__