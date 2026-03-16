#include "server.h"
#include "session.h"
#include <boost/bind/bind.hpp>

using namespace minibot::server;

namespace ph = std::placeholders;
namespace asio = boost::asio;
using asio::ip::tcp;


Session::Session(std::shared_ptr<boost::asio::ip::tcp::socket> socketPtr,
				 MinibotServer& server):
socketPtr(socketPtr), server(server){
	std::ostringstream os;
	auto ep = socketPtr->remote_endpoint();
	os << ep;
	endpoint = os.str();
	beginAsyncReceivePoll();
}


Session::~Session(){
	if(this->socketPtr)
		this->socketPtr->close();
	this->socketPtr = NULL;
}


std::string Session::getEndPointStr() const{
	return endpoint;
}


std::shared_ptr<boost::asio::ip::tcp::socket> Session::getSocketPtr() const{
	return socketPtr;
}


void Session::beginAsyncReceivePoll(){
	buffer.prepare(0xffff);
	asio::async_read(*socketPtr, buffer,
		boost::asio::transfer_at_least(8),
		boost::bind(&Session::asyncReadHandler, this,
			boost::asio::placeholders::error, boost::asio::placeholders::bytes_transferred)
	);
}


void Session::asyncReadHandler(const boost::system::error_code& error, size_t bytes_transferred){
	if(error){
		server.removeSession(endpoint);
		// delete this;
		return;
	}

	std::istream is(&buffer);

	do{
		// 1. Fetch header.
		// Header is 4 bytes and contains the size of the message
		uint16_t msgsize = peekMessageHeader(is);
		// 2. If the buffer size is smaller than the header the message is incomplete. Skip.
		if(buffer.size() < msgsize) break;
		// 3. Retrieve the message
		std::vector<char> payload = fetchPayloadFromBuffer(is);
		// 4. Enqueue the message
		server.enqueueTcpMessage( TcpMessage::make_shared(endpoint, payload) );
	}while(buffer.size() > 0);
	beginAsyncReceivePoll();
}


uint32_t Session::peekMessageHeader(std::istream& is){
	uint32_t hdr;
	is.read((char*)&hdr, sizeof(hdr));
	is.unget(); is.unget(); is.unget(); is.unget();
	return hdr;
}

std::vector<char> Session::fetchPayloadFromBuffer(std::istream& is){
	// Reads header again
	uint32_t bytesToRead;
	std::vector<char> payload;

	is.read((char*)&bytesToRead, sizeof(bytesToRead));
	payload.resize(bytesToRead);
	std::memcpy(payload.data(), &bytesToRead, sizeof(bytesToRead));
	bytesToRead-= sizeof(bytesToRead);
	is.read(payload.data() + sizeof(bytesToRead), bytesToRead);
	return payload;
}


void Session::send(const std::vector<char>& payload){
	if(!this->socketPtr || !this->socketPtr->is_open() ) return;
	// uint32_t packetsize = 4 + s.length();s
	// char buffer[packetsize];
	// buffer[0] = *((char*)&packetsize);
	// buffer[1] = *((char*)&packetsize +1);
	// for(size_t i = 0; i < s.length(); ++i)
	// 	buffer[i+2] = s[i];
	asio::write(*socketPtr, asio::buffer(payload.data(), payload.size()));
}


std::shared_ptr<Session> Session::makeShared(
			std::shared_ptr<tcp::socket> socketPtr,
			MinibotServer& server
	){
	return std::shared_ptr<Session>(new Session(socketPtr, server));
}

