#include "request.h"
#include <cstring>

using namespace minibot::client;
namespace asio = boost::asio;
using asio::ip::tcp;

union{
	struct {
		uint32_t size;
		uint32_t id;
		Command  cmd;
		float    args[4];
	}    data;
	char bytes[28];
} typedef __genrequest_t;


uint32_t Request::lastRequestId = 0;

Request::Request() : reqId(++lastRequestId), cmd(Command::Undefined){}

Request::Request(const Command& command, const std::vector<float>& args) :
	reqId(++lastRequestId), cmd(command){

	uint8_t alen = 4 < args.size() ? 4 : args.size();
	__genrequest_t grt;
	grt.data.size = 12 + alen*sizeof(float);
	grt.data.id   = this->reqId;
	grt.data.cmd  = this->cmd;
	this->payload.resize(grt.data.size, 0);
	for(uint8_t i = 0; i < alen; ++i)
		grt.data.args[i] = args[i];
	std::memcpy(this->payload.data(), grt.bytes, grt.data.size);
}


uint32_t Request::getReqId() const{
	return reqId;
}


Command Request::getCommand() const{
	return cmd;
}


std::vector<char> Request::getPayload() const{
	return payload;
}


RequestPtr Request::make_shared(Command command){
	switch(command){
		case Command::GetPWM:
			return GetPWMRequestPtr      ( new GetPWMRequest()       );
		case Command::GetSpeed:
			return GetSpeedRequestPtr    ( new GetSpeedRequest()     );
		case Command::ReadAll:
			return ReadAllRequestPtr     ( new ReadAllRequest()      );
		case Command::ReadBatt:
			return ReadBatteryRequestPtr( new ReadBatteryRequest()   );
		case Command::ReadDist:
			return ReadDistanceRequestPtr( new ReadDistanceRequest() );
		case Command::ReadFloor:
			return ReadFloorRequestPtr   ( new ReadFloorRequest()    );
		case Command::ReadLight:
			return ReadLightRequestPtr   ( new ReadLightRequest()    );
	}
	return nullptr;
}


RequestPtr Request::make_shared(Command command, float arg1, float arg2){
	switch(command){
		case Command::MV:
			return MVRequestPtr      ( new MVRequest(arg1, arg2)       );
		case Command::SetPWM2:
			return SetPWMRequestPtr  ( new SetPWMRequest(arg1, arg2)   );
		case Command::SetSpeed2:
			return SetSpeedRequestPtr( new SetSpeedRequest(arg1, arg2) );
	}
	return nullptr;

}


RequestPtr Request::make_shared(Command command, float arg1, float arg2, float arg3, float arg4){
	switch(command){
		case Command::SetPWM4:
			return SetPWMRequestPtr  ( new SetPWMRequest(arg1, arg2, arg3, arg4)   );
		case Command::SetSpeed4:
			return SetSpeedRequestPtr( new SetSpeedRequest(arg1, arg2, arg3, arg4) );
	}
	return nullptr;
}



RequestPtr Request::fromPayload(const std::vector<char>& payload){
	// Request is: 4byte size + 4byte id + 4byte command + arguments (if any).
	if( payload.size() < 12) return nullptr;

	uint32_t reqId;
	Command cmd;
	std::memcpy(&reqId, payload.data()+4, 4);
	std::memcpy(&cmd,   payload.data()+8, 4);

	RequestPtr req = RequestPtr(new Request());
	req->reqId   = reqId;
	req->cmd     = cmd;
	req->payload = payload;
	return req;
}




/* ** *****************************************************************
*
* Derived classes
*
** ** ****************************************************************/
MVRequest::MVRequest(float distance, float angle) :
	Request(Command::MV, {distance, angle}){}

GetPWMRequest::GetPWMRequest() :
	Request(Command::GetPWM, {}){}

SetPWMRequest::SetPWMRequest(float left, float right) :
	Request(Command::SetPWM2, {left, right}){}

SetPWMRequest::SetPWMRequest(float left, float right, float front, float back) :
	Request(Command::SetPWM4, {left, right, front, back}){}

GetSpeedRequest::GetSpeedRequest() :
	Request(Command::GetSpeed, {}){}

SetSpeedRequest::SetSpeedRequest(float left, float right) :
	Request(Command::SetSpeed2, {left, right}){}

SetSpeedRequest::SetSpeedRequest(float left, float right, float front, float back) :
	Request(Command::SetSpeed4, {left, right, front, back}){}

ReadAllRequest::ReadAllRequest() :
	Request(Command::ReadAll, {}){}

ReadBatteryRequest::ReadBatteryRequest() :
	Request(Command::ReadBatt, {}){}

ReadDistanceRequest::ReadDistanceRequest() :
	Request(Command::ReadDist, {}){}

ReadFloorRequest::ReadFloorRequest() :
	Request(Command::ReadFloor, {}){}

ReadLightRequest::ReadLightRequest() :
	Request(Command::ReadLight, {}){}



void MVRequest::getArgs(float& distance, float& angle){
	distance = angle = 0;
	if( payload.size() < (12+2*sizeof(float))) return;
	char* resbase = payload.data() + 12; // size + id + cmd, all 32bit
	std::memcpy(&distance, resbase + 0, sizeof(float) );
	std::memcpy(&angle,    resbase + 4, sizeof(float) );
}


void SetPWMRequest::getArgs(float& left, float& right, float& front, float& back){
	left = right = front = back = 0;
	if( payload.size() < (12+4*sizeof(float))) return;
	char* resbase = payload.data() + 12; // size + id + cmd, all 32bit
	std::memcpy(&left,  resbase +  0, sizeof(float) );
	std::memcpy(&right, resbase +  4, sizeof(float) );
	std::memcpy(&front, resbase +  8, sizeof(float) );
	std::memcpy(&back,  resbase + 12, sizeof(float) );
}


void SetSpeedRequest::getArgs(float& left, float& right, float& front, float& back){
	left = right = front = back = 0;
	if( payload.size() < (12+4*sizeof(float))) return;
	char* resbase = payload.data() + 12; // size + id + cmd, all 32bit
	std::memcpy(&left,  resbase +  0, sizeof(float) );
	std::memcpy(&right, resbase +  4, sizeof(float) );
	std::memcpy(&front, resbase +  8, sizeof(float) );
	std::memcpy(&back,  resbase + 12, sizeof(float) );
}




float MVRequest::getDistance(){
	return (float) *(payload.data() + 12);
}

float MVRequest::getAngle(){
	return (float) *(payload.data() + 16);
}

float SetPWMRequest::getLeft(){
	return (float) *(payload.data() + 12);
}

float SetPWMRequest::getRight(){
	return (float) *(payload.data() + 16);
}

float SetPWMRequest::getFront(){
	return (cmd == Command::SetPWM4) ? (float) *(payload.data() + 20) : 0;
}

float SetPWMRequest::getBack(){
	return (cmd == Command::SetPWM4) ? (float) *(payload.data() + 24) : 0;
}

float SetSpeedRequest::getLeft(){
	return (float) *(payload.data() + 12);
}

float SetSpeedRequest::getRight(){
	return (float) *(payload.data() + 16);
}

float SetSpeedRequest::getFront(){
	return (cmd == Command::SetSpeed4) ? (float) *(payload.data() + 20) : 0;
}

float SetSpeedRequest::getBack(){
	return (cmd == Command::SetSpeed4) ? (float) *(payload.data() + 24) : 0;
}


MVRequestPtr MVRequest::make_shared(float distance, float angle){
	return std::dynamic_pointer_cast<MVRequest>(
		Request::make_shared(Command::MV, distance, angle));
}


GetPWMRequestPtr GetPWMRequest::make_shared(){
	return std::dynamic_pointer_cast<GetPWMRequest>(
		Request::make_shared(Command::GetPWM));
}


SetPWMRequestPtr SetPWMRequest::make_shared(float left, float right, float front, float back){
/*
	return ( (front ==0) && (back == 0)) ?
	Request::make_shared(Command::SetPWM2, left, right) :
	Request::make_shared(Command::SetPWM4, left, right, front, back) ;
*/
	return nullptr;
}


GetSpeedRequestPtr GetSpeedRequest::make_shared(){
	return std::dynamic_pointer_cast<GetSpeedRequest>(
		Request::make_shared(Command::GetSpeed));
}


SetSpeedRequestPtr SetSpeedRequest::make_shared(float left, float right, float front, float back){
	/*
	return ( (front ==0) && (back == 0)) ?
	Request::make_shared(Command::SetSpeed2, left, right) :
	Request::make_shared(Command::SetSpeed4, left, right, front, back);
	*/
	return nullptr;
}


ReadAllRequestPtr ReadAllRequest::make_shared(){
	return std::dynamic_pointer_cast<ReadAllRequest>(
		Request::make_shared(Command::ReadAll));
}


ReadBatteryRequestPtr ReadBatteryRequest::make_shared(){
	return std::dynamic_pointer_cast<ReadBatteryRequest>(
		Request::make_shared(Command::ReadBatt));
}


ReadDistanceRequestPtr ReadDistanceRequest::make_shared(){
	return std::dynamic_pointer_cast<ReadDistanceRequest>(
		Request::make_shared(Command::ReadDist));
}


ReadFloorRequestPtr ReadFloorRequest::make_shared(){
	return std::dynamic_pointer_cast<ReadFloorRequest>(
		Request::make_shared(Command::ReadFloor));
}


ReadLightRequestPtr ReadLightRequest::make_shared(){
	return std::dynamic_pointer_cast<ReadLightRequest>(
		Request::make_shared(Command::ReadLight));
}



