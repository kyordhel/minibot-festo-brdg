#include "server.h"
#include "request.h"
#include "reply.h"
#include "driver.h"

#include <cmath>
#include <stdexcept>

#include <boost/bind/bind.hpp>

using namespace minibot::server;
using namespace minibot::client;

namespace asio = boost::asio;
using asio::ip::tcp;
// using Command    = minibot::client::Command;
// using Request    = minibot::client::Request;
// using RequestPtr = minibot::client::RequestPtr;
// using Reply      = minibot::client::Reply;
// using ReplyPtr   = minibot::client::ReplyPtr;

/* ** ********************************************************
* Local helpers
* *** *******************************************************/

/* ** *****************************************************************
* Singleton
** ** ****************************************************************/
MinibotServerPtr MinibotServer::__instance = nullptr;

MinibotServerPtr MinibotServer::instance(){
	if(MinibotServer::__instance == nullptr)
		MinibotServer::__instance = std::shared_ptr<MinibotServer>(new MinibotServer());
	return MinibotServer::__instance;
}

/* ** *****************************************************************
* Constructors
** ** ****************************************************************/
MinibotServer::MinibotServer(): port(5000), acceptorPtr(nullptr){}

MinibotServer::~MinibotServer(){
	stop();
}

/* ** *****************************************************************
* Public Methods
** ** ****************************************************************/
void MinibotServer::setPort(uint16_t port){
	if(running) throw std::runtime_error("Cannot change the connection port while the server is running");
	this->port = port;
}

	/**
	 * Gets the port used to accept incomming connections
	 */
uint16_t MinibotServer::getPort(){ return port; }


void MinibotServer::stop(){
	running = false;
	if(asyncThread.joinable())
		asyncThread.join();
}


void MinibotServer::runAsync(){
	asyncThread = std::thread(&MinibotServer::run, this);
}


void MinibotServer::run(){
	if(running) return;
	init();
	running = true;
	// Loop forever
	while(running){
		io_context.poll();
		if( queue.empty() ){
			std::this_thread::sleep_for(std::chrono::milliseconds(20));
			continue;
		}
		parseMessage( queue.consume() );
	}
}


/* ** *****************************************************************
* Protected Methods
** ** ****************************************************************/
void MinibotServer::init(){
	tcp::endpoint listen_ep{{}, port};
	acceptorPtr = std::shared_ptr<tcp::acceptor>(new tcp::acceptor(io_context, listen_ep));
	acceptorPtr->set_option(tcp::acceptor::reuse_address(true));

	std::shared_ptr<tcp::socket> socketPtr(new tcp::socket(io_context));
	acceptorPtr->async_accept(
		*socketPtr,
		boost::bind(&MinibotServer::acceptHandler, this, boost::asio::placeholders::error, socketPtr));
	acceptorPtr->listen();
	printf("Listening on port %u\n", port);
}


void MinibotServer::enqueueTcpMessage(std::shared_ptr<TcpMessage> messagePtr){
	queue.produce(messagePtr);
}


bool MinibotServer::sendTo(const std::string& cliEP, const std::vector<char>& payload){
	if (clients.find(cliEP) == clients.end()){
		fprintf(stderr, "Client %s disconnected or does not exist", cliEP.c_str());
		return false;
	}
	clients[cliEP]->send( payload );
	return true;
}


void MinibotServer::removeSession(const std::string& srep){
	if(clients.count( srep ) < 1) return;
	auto disconnected = clients[srep];
	clients.erase( srep );
}


void MinibotServer::parseMessage(std::shared_ptr<TcpMessage> msg){
	ReplyPtr reply = nullptr;
	RequestPtr req = Request::fromPayload(msg->getPayload());
	if( req == nullptr ) return;
	reply = handleRequest(req);
	if( reply == nullptr )
		reply = Reply::fromRequest(req, false);
	sendTo( msg->getSource(), reply->getPayload() );
	// printf("Received command #%d: 0x%08x\n", req->getReqId(), req->getCommand());
	// printf("Sent reply #%d: 0x%02x\n", reply->getReqId(), reply->getSuccess());
	return;
}


/* ** *****************************************************************
* Private Methods
** ** ****************************************************************/
ReplyPtr MinibotServer::handleRequest(const RequestPtr req){
	switch(req->getCommand()){
		case Command::MV:
			return handleMVReq(std::dynamic_pointer_cast<MVRequest>(req));

		case Command::GetPWM:
			return handleGetPWMReq(std::dynamic_pointer_cast<GetPWMRequest>(req));

		case Command::SetPWM2: case Command::SetPWM4:
			return handleSetPWMReq(std::dynamic_pointer_cast<SetPWMRequest>(req));

		case Command::GetSpeed:
			return handleGetSpeedReq(std::dynamic_pointer_cast<GetSpeedRequest>(req));

		case Command::SetSpeed2: case Command::SetSpeed4:
			return handleSetSpeedReq(std::dynamic_pointer_cast<SetSpeedRequest>(req));

		case Command::ReadAll:
			return handleReadAllReq(std::dynamic_pointer_cast<ReadAllRequest>(req));

		case Command::ReadBatt:
			return handleReadBattReq(std::dynamic_pointer_cast<ReadBatteryRequest>(req));

		case Command::ReadDist:
			return handleReadDistReq(std::dynamic_pointer_cast<ReadDistanceRequest>(req));

		case Command::ReadFloor:
			return handleReadFloorReq(std::dynamic_pointer_cast<ReadFloorRequest>(req));

		case Command::ReadLight:
			return handleReadLightReq(std::dynamic_pointer_cast<ReadLightRequest>(req));

		case Command::S_MV:        case Command::S_PWM:
		case Command::S_Speed:     case Command::S_ReadAll:
		case Command::S_ReadDist:  case Command::S_ReadLight:
		case Command::S_ReadFloor:
			break;
	}

	return nullptr;
}

ReplyPtr MinibotServer::handleMVReq(const minibot::client::MVRequestPtr req){
	float dx, dy, dt;
	festino::driver::mv(req->getAngle(), req->getDistance(), dx, dy, dt);
	return MVReply::fromRequest(req, dx, dy, dt);
}


ReplyPtr MinibotServer::handleGetPWMReq(const minibot::client::GetPWMRequestPtr req){
	return GetPWMReply::fromRequest(req, 0, 0, 0, 0);
}


ReplyPtr MinibotServer::handleSetPWMReq(const minibot::client::SetPWMRequestPtr req){
	return SetPWMReply::fromRequest(req, false);
}


ReplyPtr MinibotServer::handleGetSpeedReq(const minibot::client::GetSpeedRequestPtr req){
	return GetSpeedReply::fromRequest(req, 0, 0, 0, 0);
}


ReplyPtr MinibotServer::handleSetSpeedReq(const minibot::client::SetSpeedRequestPtr req){
	return SetSpeedReply::fromRequest(req, false);
}


ReplyPtr MinibotServer::handleReadAllReq(const minibot::client::ReadAllRequestPtr req){
	ReadAllReplyPtr reply = ReadAllReply::fromRequest(req);
	return reply;
}

ReplyPtr MinibotServer::handleReadBattReq(const minibot::client::ReadBatteryRequestPtr req){
	return ReadBatteryReply::fromRequest(req);
}


ReplyPtr MinibotServer::handleReadDistReq(const minibot::client::ReadDistanceRequestPtr req){
	DistSenReadPtr drp = festino::driver::readDistance();
	if( drp != nullptr )
		return ReadDistanceReply::fromRequest(req, *drp);
	ReadDistanceReply::fromRequest(req);
}

ReplyPtr MinibotServer::handleReadFloorReq(const minibot::client::ReadFloorRequestPtr req){
	return ReadFloorReply::fromRequest(req);
}


ReplyPtr MinibotServer::handleReadLightReq(const minibot::client::ReadLightRequestPtr req){
	return ReadLightReply::fromRequest(req);
}



/* ** *****************************************************************
* Event handlers
** ** ****************************************************************/
void MinibotServer::acceptHandler(const boost::system::error_code& error, std::shared_ptr<tcp::socket> socketPtr){
	if(!error){
		auto sp = Session::makeShared(socketPtr, *this);
		clients[sp->getEndPointStr()] = sp;
		printf("Connected client %s\n", sp->getEndPointStr().c_str());
	}

	std::shared_ptr<tcp::socket> nextSckt(new tcp::socket(io_context));
	acceptorPtr->async_accept(
		*nextSckt,
		boost::bind(&MinibotServer::acceptHandler, this, boost::asio::placeholders::error, nextSckt));
}
