#pragma once
#include "IConnection.hpp"

#include <gtest/gtest.h>
#include <gmock/gmock.h>


class ConnectionMock: public IConnection {
public:
	MOCK_METHOD(IConnection::Status, send, (Packet&, int), (const));
	MOCK_METHOD(IConnection::Status, recv, (Packet&, int), (const));

	MOCK_METHOD(IConnection::Status, send, (std::string const&, int), (const));
	MOCK_METHOD(IConnection::Status, recv, (std::string&, int), (const));

	MOCK_METHOD(const struct sockaddr_storage, getAddr, (), (const));
	MOCK_METHOD(int, getDescriptor, (), (const));
};

