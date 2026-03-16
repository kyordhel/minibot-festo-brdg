#include "tcp_message.h"

using namespace minibot::server;

TcpMessage::TcpMessage(const std::string& source, const std::vector<char>& payload):
	source(source), payload(payload){}

std::string& TcpMessage::getSource(){
	return source;
}

std::vector<char>& TcpMessage::getPayload(){
	return payload;
}

std::shared_ptr<TcpMessage> TcpMessage::make_shared(const std::string& source, const std::vector<char>& payload){
	return std::shared_ptr<TcpMessage>(new TcpMessage(source, payload));
}
