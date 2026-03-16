#ifndef __REQUEST_H__
#define __REQUEST_H__
#pragma once

/** @cond */
#include <memory>
#include <string>
#include <vector>
#include <boost/asio.hpp>
/** @endcond */

namespace minibot::client{

// Commands encoded in little endian
enum class Command : uint32_t {
	MV          = 0x0100,
	GetPWM      = 0x1000,
	SetPWM2     = 0x1200,
	SetPWM4     = 0x1400,
	GetSpeed    = 0x2000,
	SetSpeed2   = 0x2200,
	SetSpeed4   = 0x2400,
	ReadAll     = 0x4000,
	ReadBatt    = 0x4100,
	ReadDist    = 0x4200,
	ReadFloor   = 0x4300,
	ReadLight   = 0x4400,
	STOP        = 0x0000,

	S_MV        = 0x2020766d, // Maps to "mv  "
	S_PWM       = 0x206d7770, // Maps to "pwm "
	S_Speed     = 0x20647073, // Maps to "spd "
	S_ReadAll   = 0x20617372, // Maps to "rsa "
	S_ReadBatt  = 0x20627372, // Maps to "rsb "
	S_ReadDist  = 0x20647372, // Maps to "rsd "
	S_ReadLight = 0x206c7372, // Maps to "rsl "
	S_ReadFloor = 0x20667372, // Maps to "rsf "

	Undefined   = 0xffffffff,
};

class Request;
typedef std::shared_ptr<Request> RequestPtr;

class MVRequest;
typedef std::shared_ptr<MVRequest>           MVRequestPtr;

class GetPWMRequest;
typedef std::shared_ptr<GetPWMRequest>       GetPWMRequestPtr;
class SetPWMRequest;
typedef std::shared_ptr<SetPWMRequest>       SetPWMRequestPtr;


class GetSpeedRequest;
typedef std::shared_ptr<GetSpeedRequest>     GetSpeedRequestPtr;
class SetSpeedRequest;
typedef std::shared_ptr<SetSpeedRequest>     SetSpeedRequestPtr;

class ReadAllRequest;
typedef std::shared_ptr<ReadAllRequest>      ReadAllRequestPtr;
class ReadBatteryRequest;
typedef std::shared_ptr<ReadBatteryRequest>  ReadBatteryRequestPtr;
class ReadFloorRequest;
typedef std::shared_ptr<ReadFloorRequest>    ReadFloorRequestPtr;
class ReadLightRequest;
typedef std::shared_ptr<ReadLightRequest>    ReadLightRequestPtr;
class ReadDistanceRequest;
typedef std::shared_ptr<ReadDistanceRequest> ReadDistanceRequestPtr;

class Request{
public:
	virtual ~Request() = default;
protected:
	Request();
	Request(const Command& command, const std::vector<float>& args={});

	// Delete copy contructor and assignment
	Request(Request const& obj)        = delete;
	Request& operator=(Request const&) = delete;

public:
	/**
	 * Gets the id of the request
	 */
	uint32_t          getReqId() const;
	/**
	 * Gets the command associated to this request
	 */
	Command           getCommand() const;
	/**
	 * Returns a copy of the raw data or payload to be sent to the server as request
	 * Payload is 12+bytes structured as: uint32 size + uint32 ReqId + uint32 command + arguments (if any).
	 */
	std::vector<char> getPayload() const;

protected:
	uint32_t          reqId;
	Command           cmd;
	std::vector<char> payload;

private:
	static uint32_t lastRequestId;

public:
	static RequestPtr make_shared(Command command);
	static RequestPtr make_shared(Command command, float arg1, float arg2);
	static RequestPtr make_shared(Command command, float arg1, float arg2, float arg3, float arg4);
	// static RequestPtr make_shared(Command command, const std::string& args="");
	static RequestPtr fromPayload(const std::vector<char>& payload);

public:
	static const uint32_t RequestIdNone = -1;

};


/* ** *****************************************************************
*
* Derived classes
*
** ** ****************************************************************/
class MVRequest : public Request{
private:
	MVRequest(float distance, float angle);
	MVRequest(const MVRequest&)            = delete;
	MVRequest& operator=(MVRequest const&) = delete;

public:
	friend class Request;

public:
	void getArgs(float& distance, float& angle);
	float getDistance();
	float getAngle();

public:
	static MVRequestPtr make_shared(float distance, float angle);
};


class GetPWMRequest : public Request{
private:
	GetPWMRequest();
	GetPWMRequest(const GetPWMRequest&)            = delete;
	GetPWMRequest& operator=(GetPWMRequest const&) = delete;

public:
	friend class Request;

public:
	static GetPWMRequestPtr make_shared();
};


class SetPWMRequest : public Request{
private:
	SetPWMRequest(float left, float right);
	SetPWMRequest(float left, float right, float front, float back);
	SetPWMRequest(const SetPWMRequest&)            = delete;
	SetPWMRequest& operator=(SetPWMRequest const&) = delete;

public:
	friend class Request;

public:
	void getArgs(float& left, float& right, float& front, float& back);
	float getLeft();
	float getRight();
	float getFront();
	float getBack();

public:
	static SetPWMRequestPtr make_shared(float left, float right, float front=0, float back=0);
};


class GetSpeedRequest : public Request{
private:
	GetSpeedRequest();
	GetSpeedRequest(const GetSpeedRequest&)            = delete;
	GetSpeedRequest& operator=(GetSpeedRequest const&) = delete;

public:
	friend class Request;

public:
	static GetSpeedRequestPtr make_shared();
};


class SetSpeedRequest : public Request{
private:
	SetSpeedRequest(float left, float right);
	SetSpeedRequest(float left, float right, float front, float back);
	SetSpeedRequest(const SetSpeedRequest&)            = delete;
	SetSpeedRequest& operator=(SetSpeedRequest const&) = delete;

public:
	friend class Request;

public:
	void getArgs(float& left, float& right, float& front, float& back);
	float getLeft();
	float getRight();
	float getFront();
	float getBack();

public:
	static SetSpeedRequestPtr make_shared(float left, float right, float front=0, float back=0);
};


class ReadAllRequest : public Request{
private:
	ReadAllRequest();
	ReadAllRequest(const ReadAllRequest&)            = delete;
	ReadAllRequest& operator=(ReadAllRequest const&) = delete;

public:
	friend class Request;

public:
	static ReadAllRequestPtr make_shared();
};


class ReadFloorRequest : public Request{
private:
	ReadFloorRequest();
	ReadFloorRequest(const ReadFloorRequest&)            = delete;
	ReadFloorRequest& operator=(ReadFloorRequest const&) = delete;

public:
	friend class Request;

public:
	static ReadFloorRequestPtr make_shared();
};


class ReadLightRequest : public Request{
private:
	ReadLightRequest();
	ReadLightRequest(const ReadLightRequest&)            = delete;
	ReadLightRequest& operator=(ReadLightRequest const&) = delete;

public:
	friend class Request;

public:
	static ReadLightRequestPtr make_shared();
};


class ReadDistanceRequest : public Request{
private:
	ReadDistanceRequest();
	ReadDistanceRequest(const ReadDistanceRequest&)            = delete;
	ReadDistanceRequest& operator=(ReadDistanceRequest const&) = delete;

public:
	friend class Request;

public:
	static ReadDistanceRequestPtr make_shared();

};


class ReadBatteryRequest : public Request{
private:
	ReadBatteryRequest();
	ReadBatteryRequest(const ReadBatteryRequest&)            = delete;
	ReadBatteryRequest& operator=(ReadBatteryRequest const&) = delete;

public:
	friend class Request;

public:
	static ReadBatteryRequestPtr make_shared();

};



} // End namespace
#endif //__REQUEST_H__
