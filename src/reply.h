#ifndef __REPLY_H__
#define __REPLY_H__
#pragma once

/** @cond */
#include <memory>
#include <vector>

#include <boost/asio.hpp>
/** @endcond */

#include "hal.h"
#include "request.h"

namespace minibot::client{

class Reply;
typedef std::shared_ptr<Reply> ReplyPtr;

class MVReply;
typedef std::shared_ptr<MVReply>           MVReplyPtr;

class GetPWMReply;
typedef std::shared_ptr<GetPWMReply>       GetPWMReplyPtr;
class SetPWMReply;
typedef std::shared_ptr<SetPWMReply>       SetPWMReplyPtr;


class GetSpeedReply;
typedef std::shared_ptr<GetSpeedReply>     GetSpeedReplyPtr;
class SetSpeedReply;
typedef std::shared_ptr<SetSpeedReply>     SetSpeedReplyPtr;

class ReadAllReply;
typedef std::shared_ptr<ReadAllReply>      ReadAllReplyPtr;
class ReadBatteryReply;
typedef std::shared_ptr<ReadBatteryReply>  ReadBatteryReplyPtr;
class ReadFloorReply;
typedef std::shared_ptr<ReadFloorReply>    ReadFloorReplyPtr;
class ReadLightReply;
typedef std::shared_ptr<ReadLightReply>    ReadLightReplyPtr;
class ReadDistanceReply;
typedef std::shared_ptr<ReadDistanceReply> ReadDistanceReplyPtr;

class Reply{
public:
	virtual ~Reply() = default;

protected:
	Reply(uint32_t reqId, Command cmd, bool success, const std::vector<char>& payload);
	Reply(Reply const& obj)        = delete;
	Reply& operator=(Reply const&) = delete;

public:
	/**
	 * Gets the id of the request
	 */
	uint32_t          getReqId() const;
	/**
	 * Gets the command associated to this request.
	 * Used to produce the appropriate derived Reply class on parsing
	 */
	Command           getCommand() const;
	/**
	 * Returns a value indicating whether the associated request
	 * was successfully executed or not
	 * @return true if the request was successfully executed by the server, false otherwise
	 */
	bool              getSuccess() const;
	/**
	 * Returns a copy of the raw data or payload sent by the server as response to the received request
	 * Payload is 13+bytes structured as: uint32 size + uint32 ReqId + uint32 command + 1byte success flag + Response (if any).
	 */
	std::vector<char> getPayload() const;

	bool matches(const Request& r);
	bool matches(const RequestPtr& r);

protected:
	uint32_t          reqId;
	Command           cmd;
	bool              success;
	std::vector<char> payload;

public:
	static bool matches(const Reply& rep, const Request& req);
	static bool matches(const ReplyPtr& rep, const RequestPtr& req);
	static ReplyPtr fromPayload(const std::vector<char>& payload);
	static ReplyPtr fromRequest(const RequestPtr req, bool success=false, const std::vector<char>&results=std::vector<char>());
protected:
	static ReplyPtr fromRequest(const RequestPtr req, bool success, uint32_t argsSize);

public:
	static const uint32_t RequestIdNone = -1;
};




/* ** *****************************************************************
*
* Derived classes
*
** ** ****************************************************************/
class MVReply : public Reply{
private:
	MVReply(uint32_t reqId, Command cmd, bool success, const std::vector<char>& payload);
	MVReply(const MVReply&)            = delete;
	MVReply& operator=(MVReply const&) = delete;

public:
	bool getResult(float& dx, float& dy, float& dangle);

public:
	friend class Reply;

public:
	static MVReplyPtr fromRequest(const MVRequestPtr req);
	static MVReplyPtr fromRequest(const MVRequestPtr req, float dx, float dy, float dangle);
};


class GetPWMReply : public Reply{
private:
	GetPWMReply(uint32_t reqId, Command cmd, bool success, const std::vector<char>& payload);
	GetPWMReply(const GetPWMReply&)            = delete;
	GetPWMReply& operator=(GetPWMReply const&) = delete;

public:
	bool getResult(float& left, float& right);
	bool getResult(float& left, float& right, float& front, float& back);
	float getLeft();
	float getRight();
	float getFront();
	float getBack();

public:
	friend class Reply;

public:
	static GetPWMReplyPtr fromRequest(const GetPWMRequestPtr req);
	static GetPWMReplyPtr fromRequest(const GetPWMRequestPtr req, float left, float right, float front, float back);
};


class SetPWMReply : public Reply{
private:
	SetPWMReply(uint32_t reqId, Command cmd, bool success, const std::vector<char>& payload);
	SetPWMReply(const SetPWMReply&)            = delete;
	SetPWMReply& operator=(SetPWMReply const&) = delete;

public:
	friend class Reply;

public:
	static SetPWMReplyPtr fromRequest(const SetPWMRequestPtr req, bool success);
};


class GetSpeedReply : public Reply{
private:
	GetSpeedReply(uint32_t reqId, Command cmd, bool success, const std::vector<char>& payload);
	GetSpeedReply(const GetSpeedReply&)            = delete;
	GetSpeedReply& operator=(GetSpeedReply const&) = delete;

public:
	bool getResult(float& left, float& right);
	bool getResult(float& left, float& right, float& front, float& back);
	float getLeft();
	float getRight();
	float getFront();
	float getBack();

public:
	friend class Reply;

public:
	static GetSpeedReplyPtr fromRequest(const GetSpeedRequestPtr req);
	static GetSpeedReplyPtr fromRequest(const GetSpeedRequestPtr req, float left, float right, float front, float back);
};


class SetSpeedReply : public Reply{
private:
	SetSpeedReply(uint32_t reqId, Command cmd, bool success, const std::vector<char>& payload);
	SetSpeedReply(const SetSpeedReply&)            = delete;
	SetSpeedReply& operator=(SetSpeedReply const&) = delete;

public:
	friend class Reply;

public:
	static SetSpeedReplyPtr fromRequest(const SetSpeedRequestPtr req, bool success);
};

/* ** *****************************************************************
* ReadAllReply
** ** ****************************************************************/
class ReadAllReply : public Reply{
private:
	ReadAllReply(uint32_t reqId, Command cmd, bool success, const std::vector<char>& payload);
	ReadAllReply(const ReadAllReply&)            = delete;
	ReadAllReply& operator=(ReadAllReply const&) = delete;

public:
	bool getResult(sbatteryr_t&    batt, std::vector<avtuple_t>& dist,
		           sfloorr_t&     floor, slightr_t&   light);
	bool getResult(BatterySenRead& batt, DistSenRead& dist,
		           FloorSenRead&  floor, LightSenRead& light);

public:
	friend class Reply;

public:
	static ReadAllReplyPtr fromRequest(const ReadAllRequestPtr req);
	static ReadAllReplyPtr fromRequest(const ReadAllRequestPtr req,
		   const sbatteryr_t& batt,    const std::vector<avtuple_t>& data,
		   const sfloorr_t&   floor,   const slightr_t&   light);
	static ReadAllReplyPtr fromRequest(const ReadAllRequestPtr req,
		   const BatterySenRead& batt, const DistSenRead& dist,
		   const FloorSenRead&  floor, LightSenRead& light);
};

/* ** *****************************************************************
* ReadBatteryReply
** ** ****************************************************************/
class ReadBatteryReply : public Reply{
private:
	ReadBatteryReply(uint32_t reqId, Command cmd, bool success, const std::vector<char>& payload);
	ReadBatteryReply(const ReadBatteryReply&)            = delete;
	ReadBatteryReply& operator=(ReadBatteryReply const&) = delete;

public:
	bool getResult(sbatteryr_t& sr);
	bool getResult(BatterySenRead& sr);

public:
	friend class Reply;

public:
	static ReadBatteryReplyPtr fromRequest(const ReadBatteryRequestPtr req);
	static ReadBatteryReplyPtr fromRequest(const ReadBatteryRequestPtr req, const sbatteryr_t& sr);
	static ReadBatteryReplyPtr fromRequest(const ReadBatteryRequestPtr req, const BatterySenRead& sr);
};

/* ** *****************************************************************
* ReadFloorReply
** ** ****************************************************************/
class ReadFloorReply : public Reply{
private:
	ReadFloorReply(uint32_t reqId, Command cmd, bool success, const std::vector<char>& payload);
	ReadFloorReply(const ReadFloorReply&)            = delete;
	ReadFloorReply& operator=(ReadFloorReply const&) = delete;

public:
	bool getResult(sfloorr_t& sr);
	bool getResult(FloorSenRead& sr);

public:
	friend class Reply;

public:
	static ReadFloorReplyPtr fromRequest(const ReadFloorRequestPtr req);
	static ReadFloorReplyPtr fromRequest(const ReadFloorRequestPtr req, const sfloorr_t& sr);
	static ReadFloorReplyPtr fromRequest(const ReadFloorRequestPtr req, const FloorSenRead& sr);
};

/* ** *****************************************************************
* ReadLightReply
** ** ****************************************************************/
class ReadLightReply : public Reply{
private:
	ReadLightReply(uint32_t reqId, Command cmd, bool success, const std::vector<char>& payload);
	ReadLightReply(const ReadLightReply&)            = delete;
	ReadLightReply& operator=(ReadLightReply const&) = delete;

public:
	bool getResult(slightr_t& data);
	bool getResult(LightSenRead& sr);

public:
	friend class Reply;

public:
	static ReadLightReplyPtr fromRequest(const ReadLightRequestPtr req);
	static ReadLightReplyPtr fromRequest(const ReadLightRequestPtr req, const slightr_t& data);
	static ReadLightReplyPtr fromRequest(const ReadLightRequestPtr req, const LightSenRead& sr);
};

/* ** *****************************************************************
* ReadDistanceReply
** ** ****************************************************************/
class ReadDistanceReply : public Reply{
private:
	ReadDistanceReply(uint32_t reqId, Command cmd, bool success, const std::vector<char>& payload);
	ReadDistanceReply(const ReadDistanceReply&)            = delete;
	ReadDistanceReply& operator=(ReadDistanceReply const&) = delete;

public:
	friend class Reply;
	bool getResult(std::vector<avtuple_t>& data);
	bool getResult(DistSenRead& sr);

public:
	static ReadDistanceReplyPtr fromRequest(const ReadDistanceRequestPtr req);
	static ReadDistanceReplyPtr fromRequest(const ReadDistanceRequestPtr req, const std::vector<avtuple_t>& data);
	static ReadDistanceReplyPtr fromRequest(const ReadDistanceRequestPtr req, const DistSenRead& sr);

};

} // End Namespace
#endif //__REPLY_H__
