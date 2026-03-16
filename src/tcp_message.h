/* ** *****************************************************************
* tcp_message.h
*
* Author: Mauricio Matamoros
*
* ** *****************************************************************/
/** @file tcp_message.h
 * A TCP message
 */

#ifndef __TCP_MESSAGE_H__
#define __TCP_MESSAGE_H__
#pragma once

/** @cond */
#include <memory>
#include <string>
#include <vector>
/** @endcond */

namespace minibot::server{

class TcpMessage{
	/**
	 * Initializes a new instance of TcpMessage
	 */
	TcpMessage(const std::string& source, const std::vector<char>& payload);

	// Disable copy constructor and assignment op.
private:
	/**
	 * Copy constructor disabled
	 */
	TcpMessage(TcpMessage const& obj)        = delete;
	/**
	 * Copy assignment operator disabled
	 */
	TcpMessage& operator=(TcpMessage const&) = delete;

public:
	/**
	 * Retrieves the mesage source. Typically a string
	 * representation of the remote endpoint of the network
	 * client that sends the message
	 * @return The message source
	 */
	std::string& getSource();

	/**
	 * Retrieves the payload contained in the packet
	 * @return The message contained in the packet
	 */
	std::vector<char>& getPayload();

private:
	/**
	 * The message source. Typically a string representation of the
	 * remote endpoint of the network client that sends the message
	 */
	std::string source;
	/**
	 * The content of the message
	 */
	std::vector<char> payload;


public:
	/**
	 * Returns a shared pointer to a new instance of TcpMessage
	 * @param source    The message source
	 * @param message   The message contents
	 */
	static std::shared_ptr<TcpMessage> make_shared(const std::string& source, const std::vector<char>& payload);

};

} // end namespace
#endif // __TCP_MESSAGE_H__
