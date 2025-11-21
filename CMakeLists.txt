cmake_minimum_required(VERSION 3.31)
project(http-server)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(server src/server.cpp src/http-parser.cpp)

if (WIN32)
  target_link_libraries(server PRIVATE ws2_32)
endif()
