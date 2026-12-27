cmake_minimum_required(VERSION 3.10 FATAL_ERROR)

project(cppserv LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)

FetchContent_MakeAvailable(googletest)

set(HEADERDIR include/)
set(SRCDIR src/)
set(TESTDIR test/) 


set(HEADERFILES 
	ConsoleLogger.hpp
	IConnection.hpp
	ILogger.hpp
	ISocket.hpp
	TcpCallee.hpp
	TcpCaller.hpp
	TcpConnection.hpp
	TcpSocket.hpp
)

set(SRCFILES
	ConsoleLogger.cpp
	TcpCallee.cpp
	TcpCaller.cpp
	TcpConnection.cpp
	TcpSocket.cpp
	Resolver.cpp
)

set(TESTFILES
	network_test.cpp
)

list(TRANSFORM HEADERFILES PREPEND ${HEADERDIR})
list(TRANSFORM SRCFILES PREPEND ${SRCDIR})
list(TRANSFORM TESTFILES PREPEND ${TESTDIR})

add_library(network OBJECT ${SRCFILES})
target_include_directories(network PRIVATE ${HEADERDIR})
target_compile_options(network PRIVATE -Wall -Wextra -g)


add_executable(network_test ${TESTDIR}main_test.cpp ${TESTFILES})
target_compile_options(network_test PRIVATE -Wall -Wextra -g)
target_include_directories(network_test PRIVATE ${HEADERDIR})
target_link_libraries(network_test network gtest gtest_main)




