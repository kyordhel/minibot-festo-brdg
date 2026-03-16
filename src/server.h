/* ** *****************************************************************
* server.h
*
* Author: Mauricio Matamoros
*
* ** *****************************************************************/
/** @file server.h
 * Definition of the Server class for the minibot
 */
#ifndef __MINIBOT_SERVER_H__
#define __MINIBOT_SERVER_H__
#pragma once

/** @cond */
#include <thread>
#include <string>
#include <iomanip>
#include <unordered_map>

#include <boost/asio.hpp>
/** @endcond */

#include "request.h"
#include "reply.h"
#include "session.h"
#include "tcp_message.h"
#include "sync_queue.h"

namespace minibot::server{

class MinibotServer;
typedef std::shared_ptr<MinibotServer> MinibotServerPtr;


/**
 * Implements a tcp server to remotely interface with the minibot
 */
class MinibotServer{
/* ** *****************************************************************
* Singleton
** ** ****************************************************************/
private:
	static MinibotServerPtr __instance;
public:
	static MinibotServerPtr instance();

/* ** *****************************************************************
* Constructors
** ** ****************************************************************/
public:
	~MinibotServer();
/* ** *****************************************************************
* Public methods
** ** ****************************************************************/
public:
	/**
	 * Sets the port to accept incomming connections
	 */
	void setPort(uint16_t port);

	/**
	 * Gets the port used to accept incomming connections
	 */
	uint16_t getPort();

	/**
	 * Runs the server,
	 * It blocks the calling thread until the server shutdowns
	 */
	void run();

	/**
	 * Runs the server in a separate thread, returning immediatelly
	 */
	void runAsync();

	/**
	 * Stops the server, regardless of whether it is running synchronously or asynchronously
	 */
	void stop();



/* ** *****************************************************************
* Friends (frienship is magic)
** ** ****************************************************************/
	friend class Session;


/* ** *****************************************************************
* Protected methods
** ** ****************************************************************/
protected:
	/**
	 * Initializes the server
	 */

	void init();
	/**
	 * Enqueues a received TCP message in the server's message queue
	 * @param messagePtr A pointer to the received message
	 */
	void enqueueTcpMessage(std::shared_ptr<TcpMessage> messagePtr);

	/**
	 * Removes a session from the server. Called by Session upon disconnection.
	 * @param sPtr The remote endpoint of the session to remove.
	 */
	void removeSession(const std::string& srep);

	/**
	 * Handles incomming connections and starts an asynchronous accept again
	 * @param error      Error produced when accepting the connection
	 * @param socketPtr  A ponter to the socket used to connect with the remote client
	 *                   if the connection succeeded
	 */
	void acceptHandler(const boost::system::error_code& error, std::shared_ptr<boost::asio::ip::tcp::socket> socketPtr);

	/**
	 * Handles incomming data through a socket
	 * @param error Error produced when accepting the connection
	 * @param peer  The number of bytes transferred
	 */
	void asyncReadHandler(const boost::system::error_code& error, size_t bytes_transferred);

	/**
	 * Sends a message to the specified client.
	 * @param  destPort   A string representation of the client's
	 *                    remote endpoint
	 * @param  message    The message to be published
	 * @return            true if the message was sent successfully,
	 *                    false otherwise
	 */
	bool sendTo(const std::string& cliEP, const std::vector<char>& message);


	/**
	 * Parses messages received through the network.
	 * Format must be: uint32 size + uint32 request id + uint32 command + var args
	 * Commands are documented in Request.h
	 *
	 * @param m The received message
	 */
	void parseMessage(std::shared_ptr<TcpMessage> m);


	/**
	 * Acknowledges reception/excecution of a command
	 * @param message   The message to acknowledge
	 * @param success   Optional. Indicates whether the command contained in the message
	 *                  was successfully executed. Default: false.
	 * @param response  Optional. Contains the execution result of the command contained
	 *                  in the message, if any. Default: an empty string.
	 */
	void acknowledgeMessage(std::shared_ptr<TcpMessage> message, bool success=false);


	minibot::client::ReplyPtr handleMVReq(const minibot::client::MVRequestPtr req);
	minibot::client::ReplyPtr handleGetPWMReq(const minibot::client::GetPWMRequestPtr req);
	minibot::client::ReplyPtr handleSetPWMReq(const minibot::client::SetPWMRequestPtr req);
	minibot::client::ReplyPtr handleGetSpeedReq(const minibot::client::GetSpeedRequestPtr req);
	minibot::client::ReplyPtr handleSetSpeedReq(const minibot::client::SetSpeedRequestPtr req);
	minibot::client::ReplyPtr handleReadAllReq(const minibot::client::ReadAllRequestPtr req);
	minibot::client::ReplyPtr handleReadBattReq(const minibot::client::ReadBatteryRequestPtr req);
	minibot::client::ReplyPtr handleReadDistReq(const minibot::client::ReadDistanceRequestPtr req);
	minibot::client::ReplyPtr handleReadFloorReq(const minibot::client::ReadFloorRequestPtr req);
	minibot::client::ReplyPtr handleReadLightReq(const minibot::client::ReadLightRequestPtr req);

/* ** *****************************************************************
* Private methods
** ** ****************************************************************/
private:
	/**
	 * Handles a request for a known command
	 * @param  req The request to handle
	 * @return     true if the request was successfully handled, false otherwise
	 */
	minibot::client::ReplyPtr handleRequest(const minibot::client::RequestPtr req);


/* ** *****************************************************************
* Private Constructors
** ** ****************************************************************/
private:
	// Set to private due to Singleton pattern
	MinibotServer();

	// Disable copy constructor and assignment op.
	/**
	 * Copy constructor disabled
	 */
	MinibotServer(MinibotServer const& obj)        = delete;
	/**
	 * Copy assignment operator disabled
	 */
	MinibotServer& operator=(MinibotServer const&) = delete;



/* ** *****************************************************************
* Protected attributes
** ** ****************************************************************/
protected:
	/**
	 * Internal flag that keeps the bridge running.
	 * It is set to true by run() until changed to false by stop() or
	 * unless an external event modifies it.
	 */
	bool running;

	/**
	 * The syncrhonous queue used to pass messages across threads.
	 */
	sync_queue<std::shared_ptr<TcpMessage>> queue;

	/**
	 * Thread used to asynchronously run the server
	 */
	std::thread asyncThread;

	/**
	 * Stores the port where this server accepts connections
	 */
	uint16_t port;

	/**
	 * Context required for async connections
	 */
	boost::asio::io_context io_context;

	/**
	 * Pointer to an acceptor objects that handles incomming connections
	 */
	std::shared_ptr<boost::asio::ip::tcp::acceptor> acceptorPtr;

	/**
	 * Active connections to tcp clients
	 */
	std::unordered_map<std::string, std::shared_ptr<Session>> clients;
};

} // End namespace
#endif // __MINIBOT_SERVER_H__
