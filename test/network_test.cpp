#include "TcpSocket.hpp"
#include "TcpConnection.hpp"
#include "Resolver.hpp"
#include "ConsoleLogger.hpp"
#include <gtest/gtest.h>


TEST(SocketTest, SocketConstructor) {

	auto tcpSocket = std::make_unique<TcpSocket>("127.0.0.1", 4242);

	Resolver resolver;
	SocketParams serverParams(AF_INET, SOCK_STREAM, SockRole::SOCK_CLI, false);

	auto serv = (*tcpSocket).connect(resolver.resolve("localhost", "4243", serverParams));

}

	




