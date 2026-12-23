cmake_minimum_required(VERSION 3.16)

project(TcpSocketServerClient VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Boost CONFIG REQUIRED)
find_package(Threads REQUIRED)

add_executable(tcp_server server/main.cpp)
add_executable(tcp_client client/main.cpp)

target_link_libraries(tcp_server PRIVATE
    Boost::boost
    Threads::Threads
)

target_link_libraries(tcp_client PRIVATE
    Boost::boost
    Threads::Threads
)
