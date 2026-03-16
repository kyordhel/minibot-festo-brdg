#include "reply.h"
#include <cstring>

using namespace minibot::client;
namespace asio = boost::asio;
using asio::ip::tcp;


Reply::Reply(uint32_t reqId, Command cmd, bool success, const std::vector<char>& payload):
	reqId(reqId), cmd(cmd), success(success), payload(payload){}


uint32_t Reply::getReqId() const{
	return reqId;
}


Command Reply::getCommand() const{
	return cmd;
}


bool Reply::getSuccess() const{
	return success;
}



std::vector<char> Reply::getPayload() const{
	return payload;
}



bool Reply::matches(const Request& r){
	return (r.getReqId() == reqId) && (r.getCommand() == cmd);
}



bool Reply::matches(const RequestPtr& r){
	if(!r) return false;
	return (r->getReqId() == reqId) && (r->getCommand() == cmd);
}



bool Reply::matches(const Reply& rep, const Request& req){
	return (rep.getReqId() == req.getReqId()) && (rep.getCommand() == req.getCommand());

}



bool Reply::matches(const ReplyPtr& rep, const RequestPtr& req){
	if(!rep || !req) return false;
	return (rep->getReqId() == req->getReqId()) && (rep->getCommand() == req->getCommand());
}


ReplyPtr Reply::fromPayload(const std::vector<char>& payload){
	// Reply is: 4byte size + 4byte ReqId + 4byte command + 1byte success flag + Response (if any).
	// printf("Reply::fromPayload (%lu bytes)\n", payload.size());
	if( payload.size() < 13) return nullptr;


	Command cmd;
	uint32_t size, reqId;
	std::memcpy(&size,  payload.data()+0, 4);
	std::memcpy(&reqId, payload.data()+4, 4);
	std::memcpy(&cmd,   payload.data()+8, 4);
	bool success = payload[12];

	// printf("Parsed reply #%d: %08x=0x%02x\n", reqId, (uint32_t)cmd, success);

	switch(cmd){
		case Command::MV:
			return MVReplyPtr(new MVReply(reqId, cmd, success, payload));
		case Command::GetPWM:
			return GetPWMReplyPtr(new GetPWMReply(reqId, cmd, success, payload));
		case Command::SetPWM2: case Command::SetPWM4:
			return SetPWMReplyPtr(new SetPWMReply(reqId, cmd, success, payload));
		case Command::GetSpeed:
			return GetSpeedReplyPtr(new GetSpeedReply(reqId, cmd, success, payload));
		case Command::SetSpeed2: case Command::SetSpeed4:
			return SetSpeedReplyPtr(new SetSpeedReply(reqId, cmd, success, payload));
		case Command::ReadAll:
			return ReadAllReplyPtr(new ReadAllReply(reqId, cmd, success, payload));
		case Command::ReadBatt:
			return ReadBatteryReplyPtr(new ReadBatteryReply(reqId, cmd, success, payload));
		case Command::ReadDist:
			return ReadDistanceReplyPtr(new ReadDistanceReply(reqId, cmd, success, payload));
		case Command::ReadFloor:
			return ReadFloorReplyPtr(new ReadFloorReply(reqId, cmd, success, payload));
		case Command::ReadLight:
			return ReadLightReplyPtr(new ReadLightReply(reqId, cmd, success, payload));
	}
	return ReplyPtr(new Reply(reqId, cmd, success, payload));
}


ReplyPtr Reply::fromRequest(const RequestPtr req, bool success, uint32_t argsSize){
	uint32_t reqId, size;
	std::vector<char> payload;

	size        = 13 + argsSize;
	reqId       = req->getReqId();
	Command cmd = req->getCommand();
	payload.resize(size);
	std::memcpy(payload.data() +  0, &size,           4);
	std::memcpy(payload.data() +  4, &reqId,          4);
	std::memcpy(payload.data() +  8, &cmd,            4);
	std::memcpy(payload.data() + 12, &success,        1);

	return Reply::fromPayload(payload);
}

ReplyPtr Reply::fromRequest(const RequestPtr req, bool success, const std::vector<char>&results){
	ReplyPtr reply = Reply::fromRequest(req, success, results.size());
	if ( results.size() )
		std::memcpy(reply->payload.data() + 13, results.data(),  results.size());
	return reply;
}



/* ** *****************************************************************
*
* Derived classes
*
** ** ****************************************************************/
template <typename T>
static T cast_byte_array(const char* array, size_t offset=0);

MVReply::MVReply(uint32_t reqId, Command cmd, bool success, const std::vector<char>& payload) :
	Reply(reqId, cmd, success, payload){}

GetPWMReply::GetPWMReply(uint32_t reqId, Command cmd, bool success, const std::vector<char>& payload) :
	Reply(reqId, cmd, success, payload){}

SetPWMReply::SetPWMReply(uint32_t reqId, Command cmd, bool success, const std::vector<char>& payload) :
	Reply(reqId, cmd, success, payload){}

GetSpeedReply::GetSpeedReply(uint32_t reqId, Command cmd, bool success, const std::vector<char>& payload) :
	Reply(reqId, cmd, success, payload){}

SetSpeedReply::SetSpeedReply(uint32_t reqId, Command cmd, bool success, const std::vector<char>& payload) :
	Reply(reqId, cmd, success, payload){}

ReadAllReply::ReadAllReply(uint32_t reqId, Command cmd, bool success, const std::vector<char>& payload) :
	Reply(reqId, cmd, success, payload){}

ReadBatteryReply::ReadBatteryReply(uint32_t reqId, Command cmd, bool success, const std::vector<char>& payload) :
	Reply(reqId, cmd, success, payload){}

ReadDistanceReply::ReadDistanceReply(uint32_t reqId, Command cmd, bool success, const std::vector<char>& payload) :
	Reply(reqId, cmd, success, payload){}

ReadFloorReply::ReadFloorReply(uint32_t reqId, Command cmd, bool success, const std::vector<char>& payload) :
	Reply(reqId, cmd, success, payload){}

ReadLightReply::ReadLightReply(uint32_t reqId, Command cmd, bool success, const std::vector<char>& payload) :
	Reply(reqId, cmd, success, payload){}



bool MVReply::getResult(float& dx, float& dy, float& dt){
	dx = dy = dt = 0;
	if( !success || payload.size() < ( 13+3*sizeof(float))) return false;

	char* resbase = payload.data() + 13;
	std::memcpy(&dx, resbase + 0, sizeof(float) );
	std::memcpy(&dy, resbase + 4, sizeof(float) );
	std::memcpy(&dt, resbase + 8, sizeof(float) );

	return true;
}


bool GetPWMReply::getResult(float& left, float& right){
	left = right = 0;
	if( !success || payload.size() < (13+2*sizeof(float))) return false;
	char* resbase = payload.data() + 13;
	std::memcpy(&left,  resbase +  0, sizeof(float) );
	std::memcpy(&right, resbase +  4, sizeof(float) );
	return true;
}


bool GetPWMReply::getResult(float& left, float& right, float& front, float& back){
	left = right = front = back = 0;
	if( !success || payload.size() < (13+4*sizeof(float))) return false;
	char* resbase = payload.data() + 13;
	std::memcpy(&left,  resbase +  0, sizeof(float) );
	std::memcpy(&right, resbase +  4, sizeof(float) );
	std::memcpy(&front, resbase +  8, sizeof(float) );
	std::memcpy(&back,  resbase + 12, sizeof(float) );
	return true;
}


bool GetSpeedReply::getResult(float& left, float& right){
	left = right = 0;
	if( !success || payload.size() < (13+2*sizeof(float))) return false;
	char* resbase = payload.data() + 13; // size + id + cmd + success
	std::memcpy(&left,  resbase +  0, sizeof(float) );
	std::memcpy(&right, resbase +  4, sizeof(float) );
	return true;
}


bool GetSpeedReply::getResult(float& left, float& right, float& front, float& back){
	left = right = front = back = 0;
	if( !success || payload.size() < (13+4*sizeof(float))) return false;
	char* resbase = payload.data() + 13; // size + id + cmd + success
	std::memcpy(&left,  resbase +  0, sizeof(float) );
	std::memcpy(&right, resbase +  4, sizeof(float) );
	std::memcpy(&front, resbase +  8, sizeof(float) );
	std::memcpy(&back,  resbase + 12, sizeof(float) );
	return true;
}



float GetPWMReply::getLeft(){
	return (float) *(payload.data() + 13);
}

float GetPWMReply::getRight(){
	return (float) *(payload.data() + 17);
}

float GetPWMReply::getFront(){
	return (float) *(payload.data() + 21);
}

float GetPWMReply::getBack(){
	return (float) *(payload.data() + 25);
}


float GetSpeedReply::getLeft(){
	return (float) *(payload.data() + 13);
}

float GetSpeedReply::getRight(){
	return (float) *(payload.data() + 17);
}

float GetSpeedReply::getFront(){
	return (float) *(payload.data() + 21);
}

float GetSpeedReply::getBack(){
	return (float) *(payload.data() + 25);
}





MVReplyPtr MVReply::fromRequest(const MVRequestPtr req){
	return std::dynamic_pointer_cast<MVReply>(
		Reply::fromRequest(req, false, 0));
}


MVReplyPtr MVReply::fromRequest(const MVRequestPtr req, float dx, float dy, float dt){
	MVReplyPtr reply = std::dynamic_pointer_cast<MVReply>(
		Reply::fromRequest(req, true, 3 * sizeof(float) ));

	char* plb = reply->payload.data() + 13;
	std::memcpy(plb +  0, &dx, sizeof(float));
	std::memcpy(plb +  4, &dy, sizeof(float));
	std::memcpy(plb +  8, &dt, sizeof(float));

	return reply;
}


GetPWMReplyPtr GetPWMReply::fromRequest(const GetPWMRequestPtr req){
	return std::dynamic_pointer_cast<GetPWMReply>(
		Reply::fromRequest(req, false, 0));
}


GetPWMReplyPtr GetPWMReply::fromRequest(const GetPWMRequestPtr req, float left, float right, float front, float back){
	GetPWMReplyPtr reply = std::dynamic_pointer_cast<GetPWMReply>(
		Reply::fromRequest(req, true, 4 * sizeof(float) ));

	char* plb = reply->payload.data() + 13;
	std::memcpy(plb +  0, &left,  sizeof(float));
	std::memcpy(plb +  4, &right, sizeof(float));
	std::memcpy(plb +  8, &front, sizeof(float));
	std::memcpy(plb + 12, &back,  sizeof(float));

	return reply;
}


SetPWMReplyPtr SetPWMReply::fromRequest(const SetPWMRequestPtr req, bool success){
	SetPWMReplyPtr reply = std::dynamic_pointer_cast<SetPWMReply>(
		Reply::fromRequest(req, success, 0));

	return reply;
}


GetSpeedReplyPtr GetSpeedReply::fromRequest(const GetSpeedRequestPtr req){
	return std::dynamic_pointer_cast<GetSpeedReply>(
		Reply::fromRequest(req, false, 0));
}


GetSpeedReplyPtr GetSpeedReply::fromRequest(const GetSpeedRequestPtr req, float left, float right, float front, float back){
	GetSpeedReplyPtr reply = std::dynamic_pointer_cast<GetSpeedReply>(
		Reply::fromRequest(req, true, 4 * sizeof(float) ));

	char* plb = reply->payload.data() + 13;
	std::memcpy(plb +  0, &left,  sizeof(float));
	std::memcpy(plb +  4, &right, sizeof(float));
	std::memcpy(plb +  8, &front, sizeof(float));
	std::memcpy(plb + 12, &back,  sizeof(float));

	return reply;
}


SetSpeedReplyPtr SetSpeedReply::fromRequest(const SetSpeedRequestPtr req, bool success){
	SetSpeedReplyPtr reply = std::dynamic_pointer_cast<SetSpeedReply>(
		Reply::fromRequest(req, success, 0));

	return reply;
}


/* ** *****************************************************************
* ReadAllReply
** ** ****************************************************************/
bool ReadAllReply::getResult(sbatteryr_t&    batt, std::vector<avtuple_t>& dist,
	                         sfloorr_t&     floor, slightr_t&   light){
	static const uint16_t
	distaszoffset = 13 + sizeof(sbatteryr_t) + sizeof(sfloorr_t)
	                   + sizeof(slightr_t);
	static const uint16_t
	minplsize     = distaszoffset + sizeof(uint16_t);

	// Verify payload length is consistent and well formed
	if( !success || payload.size() < minplsize ) return false;
	uint16_t distasz;
	std::memcpy(&distasz, payload.data() + distaszoffset, sizeof(uint16_t));
	if( payload.size() < (minplsize + distasz * sizeof(avtuple_t)) )
		return false;

	char* resbase = payload.data() + 13;
	dist.resize(distasz);
	std::memcpy(&batt,   resbase, sizeof(sbatteryr_t) );
	resbase+= sizeof(sbatteryr_t);
	std::memcpy(&floor,  resbase, sizeof(sfloorr_t)   );
	resbase+= sizeof(sfloorr_t);
	std::memcpy(&light,  resbase, sizeof(slightr_t)   );
	resbase+= sizeof(slightr_t) + sizeof(uint16_t);
	std::memcpy(dist.data(), resbase, distasz * sizeof(avtuple_t) );

	return true;
}


bool ReadAllReply::getResult(BatterySenRead& batt, DistSenRead& dist,
		                     FloorSenRead&  floor, LightSenRead& light){
	return ReadAllReply::getResult(batt.reading,   dist.readings,
		                           floor.readings, light.readings);
}

ReadAllReplyPtr ReadAllReply::fromRequest(const ReadAllRequestPtr req){
	return std::dynamic_pointer_cast<ReadAllReply>(
		Reply::fromRequest(req, false, 0));
}


ReadAllReplyPtr
ReadAllReply::fromRequest(const ReadAllRequestPtr req,
		                  const sbatteryr_t& batt,    const std::vector<avtuple_t>& dist,
		                  const sfloorr_t&   floor,   const slightr_t&   light){
	// Distance array size
	uint16_t dstasz = dist.size();
	// Distance array payload size
	uint16_t dstpsz = sizeof(uint16_t) + dstasz * sizeof(avtuple_t);
	// Whiole payload size
	uint16_t plsize = sizeof(sbatteryr_t) + sizeof(sfloorr_t) + sizeof(slightr_t) + dstpsz;

	ReadAllReplyPtr reply = std::dynamic_pointer_cast<ReadAllReply>(
		Reply::fromRequest(req, true, plsize));

	char* resbase = reply->payload.data() + 13;
	// std::memcpy(resbase, &batt.voltage, sizeof(float) );
	// resbase+= sizeof(float);
	// std::memcpy(resbase, &batt.percentage, sizeof(int8_t) );
	// resbase+= sizeof(int8_t);
	std::memcpy(resbase, &batt, sizeof(sbatteryr_t) );
	resbase+= sizeof(sbatteryr_t);
	std::memcpy(resbase, &floor, sizeof(sfloorr_t) );
	resbase+= sizeof(sfloorr_t);
	std::memcpy(resbase, &light, sizeof(slightr_t) );
	resbase+= sizeof(slightr_t);
	std::memcpy(resbase, &dstasz, sizeof(uint16_t) );
	resbase+= sizeof(uint16_t);
	std::memcpy(resbase, dist.data(), dstasz * sizeof(avtuple_t) );

	return reply;
}


ReadAllReplyPtr
ReadAllReply::fromRequest(const ReadAllRequestPtr req,
		                  const BatterySenRead& batt, const DistSenRead& dist,
		                  const FloorSenRead&  floor, LightSenRead& light){
	return ReadAllReply::fromRequest(req, batt.reading,   dist.readings,
		                                  floor.readings, light.readings);
}

/* ** *****************************************************************
* ReadBatteryReply
** ** ****************************************************************/
bool ReadBatteryReply::getResult(sbatteryr_t& sr){
	sr.voltage    = -1;
	sr.percentage = -1;

	if( !success || (payload.size() < (13 + sizeof(sbatteryr_t))) ) return false;
	char* resbase = payload.data() + 13;
	std::memcpy(&sr, resbase, sizeof(sbatteryr_t) );
	/*
	if( !success || (payload.size() < 18) ) return false;
	std::memcpy(&sr.voltage,    resbase, sizeof(float)   );
	resbase+= sizeof(float);
	std::memcpy(&sr.percentage, resbase, sizeof(uint8_t) );
	*/

	return true;
}


bool ReadBatteryReply::getResult(BatterySenRead& sr){
	sr.reading = (sbatteryr_t){-1, -1};

	if( !success || payload.size() < (13+sizeof(sbatteryr_t))) return false;
	char* resbase = payload.data() + 13;
	std::memcpy(&sr.reading, resbase, sizeof(sbatteryr_t) );
	return true;
}


ReadBatteryReplyPtr ReadBatteryReply::fromRequest(const ReadBatteryRequestPtr req){
	return std::dynamic_pointer_cast<ReadBatteryReply>(
		Reply::fromRequest(req, false, 0));
}

ReadBatteryReplyPtr ReadBatteryReply::fromRequest(const ReadBatteryRequestPtr req, const sbatteryr_t& sr){
	ReadBatteryReplyPtr reply = std::dynamic_pointer_cast<ReadBatteryReply>(
		Reply::fromRequest(req, true, sizeof(sbatteryr_t)));

	char* resbase = reply->payload.data() + 13;
	std::memcpy(resbase, &sr, sizeof(sbatteryr_t));

	return reply;
}



ReadBatteryReplyPtr ReadBatteryReply::fromRequest(const ReadBatteryRequestPtr req, const BatterySenRead& sr){
	return ReadBatteryReply::fromRequest(req, sr.reading);
}


/* ** *****************************************************************
* ReadDistanceReply
** ** ****************************************************************/
bool ReadDistanceReply::getResult(std::vector<avtuple_t>& data){
	printf("ReadDistanceReply::getResult\n");
	printf("\tsuccess=%d\n", success);
	printf("\t%lu = %lu\n", payload.size()-13, sizeof(uint16_t));
	if( !success || payload.size() < (13+sizeof(uint16_t))) return false;

	uint16_t alen;
	char* resbase = payload.data() + 13;
	std::memcpy(&alen, resbase, sizeof(uint16_t));
	printf("\talen = %u\n", alen);
	printf("\t%lu = %lu\n", payload.size()-13, sizeof(uint16_t) + alen * sizeof(avtuple_t));
	if( payload.size() < (13 + sizeof(uint16_t) + alen * sizeof(avtuple_t))) return false;

	data.resize(alen);
	resbase+= sizeof(uint16_t);
	std::memcpy(data.data(), resbase, alen * sizeof(avtuple_t));

	return true;
}


bool ReadDistanceReply::getResult(DistSenRead& sr){
	return getResult(sr.readings);
}


ReadDistanceReplyPtr ReadDistanceReply::fromRequest(const ReadDistanceRequestPtr req){
	return std::dynamic_pointer_cast<ReadDistanceReply>(
		Reply::fromRequest(req, false, 0));
}


ReadDistanceReplyPtr ReadDistanceReply::fromRequest(const ReadDistanceRequestPtr req, const std::vector<avtuple_t>& data){
	ReadDistanceReplyPtr reply = std::dynamic_pointer_cast<ReadDistanceReply>(
		Reply::fromRequest(req, true, sizeof(uint16_t) + data.size() * sizeof(avtuple_t)));

	uint16_t alen = data.size();
	char* resbase = reply->payload.data() + 13;
	std::memcpy(resbase, &alen, sizeof(uint16_t));
	resbase+= sizeof(uint16_t);
	std::memcpy(resbase, data.data(), data.size() * sizeof(avtuple_t));

	return reply;
}


ReadDistanceReplyPtr ReadDistanceReply::fromRequest(const ReadDistanceRequestPtr req, const DistSenRead& sr){
	return ReadDistanceReply::fromRequest(req, sr.readings);
}

/* ** *****************************************************************
* ReadFloorReply
** ** ****************************************************************/
bool ReadFloorReply::getResult(sfloorr_t& sr){
	for(uint8_t i = 0; i < 4; ++i) sr.data[i] = -1;

	if( !success || payload.size() < (13+sizeof(sfloorr_t))) return false;
	char* resbase = payload.data() + 13;
	std::memcpy(&sr, resbase, sizeof(sfloorr_t) );
	return true;
}


bool ReadFloorReply::getResult(FloorSenRead& sr){
	sr.readings = (sfloorr_t){-1, -1, -1, -1};

	if( !success || payload.size() < (13+sizeof(sfloorr_t))) return false;
	char* resbase = payload.data() + 13;
	std::memcpy(&sr.readings, resbase, sizeof(sfloorr_t) );
	return true;
}


ReadFloorReplyPtr ReadFloorReply::fromRequest(const ReadFloorRequestPtr req){
	return std::dynamic_pointer_cast<ReadFloorReply>(
		Reply::fromRequest(req, false, 0));
}


ReadFloorReplyPtr ReadFloorReply::fromRequest(const ReadFloorRequestPtr req, const sfloorr_t& data){
	ReadFloorReplyPtr reply = std::dynamic_pointer_cast<ReadFloorReply>(
		Reply::fromRequest(req, true, sizeof(sfloorr_t)));

	char* resbase = reply->payload.data() + 13;
	std::memcpy(resbase, &data, sizeof(sfloorr_t));

	return reply;
}


ReadFloorReplyPtr ReadFloorReply::fromRequest(const ReadFloorRequestPtr req, const FloorSenRead& sr){
	return ReadFloorReply::fromRequest(req, sr.readings);
}

/* ** *****************************************************************
* ReadLightReply
** ** ****************************************************************/
bool ReadLightReply::getResult(slightr_t& data){
	for(uint8_t i = 0; i < 8; ++i) data.data[i] = (avtuple_t){-1,-1};

	if( !success || payload.size() < (13+sizeof(slightr_t))) return false;
	char* resbase = payload.data() + 13;
	std::memcpy(&data, resbase, sizeof(slightr_t) );
	return true;
}


bool ReadLightReply::getResult(LightSenRead& sr){
	return ReadLightReply::getResult(sr.readings);
}


ReadLightReplyPtr ReadLightReply::fromRequest(const ReadLightRequestPtr req){
	return std::dynamic_pointer_cast<ReadLightReply>(
		Reply::fromRequest(req, false, 0));
}


ReadLightReplyPtr ReadLightReply::fromRequest(const ReadLightRequestPtr req, const slightr_t& data){
	ReadLightReplyPtr reply = std::dynamic_pointer_cast<ReadLightReply>(
		Reply::fromRequest(req, true, sizeof(avtuple_t) * 8));

	char* resbase = reply->payload.data() + 13;
	std::memcpy(resbase, &data, sizeof(slightr_t));

	return reply;
}


ReadLightReplyPtr ReadLightReply::fromRequest(const ReadLightRequestPtr req, const LightSenRead& sr){
	return ReadLightReply::fromRequest(req, sr.readings);
}

/* ** *****************************************************************
* Helpers
** ** ****************************************************************/
template <typename T>
static T cast_byte_array(const char* array, size_t offset){
	T var;
	std::memcpy(&var, array + offset, sizeof(T));
	return var;
}


