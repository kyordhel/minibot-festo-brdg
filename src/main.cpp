/*
For the node implementation of the bridge check driver.h/cpp
For the server implementation of the bridge check server.h/cpp
*/

#include "server.h"
#include "hal.h"
#include "driver.h"

using MinibotServer    = minibot::server::MinibotServer;
using MinibotServerPtr = minibot::server::MinibotServerPtr;


int main(int argc, char** argv){
	MinibotServerPtr server;
	festino::driver::init();
	server = MinibotServer::instance();
	server->setPort( 9000 );
	printf("Minibot server running on port 9000");
	server->run();
	server->stop();
	printf("\n");
	return 0;
}



