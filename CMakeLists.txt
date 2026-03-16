cmake_minimum_required(VERSION 3.28)
project(tcp-gui-server-client)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(imgui)
add_subdirectory(client)
add_subdirectory(server)
add_subdirectory(serverIteration)
