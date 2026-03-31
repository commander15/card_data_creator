cmake_minimum_required(VERSION 3.30)

project(CardDataCreator VERSION 1.0)

set(CMAKE_AUTOMOC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

find_package(Qt6 REQUIRED COMPONENTS Core HttpServer Widgets Network)

add_subdirectory(server)
add_subdirectory(client)
