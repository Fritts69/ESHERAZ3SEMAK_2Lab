cmake_minimum_required(VERSION 3.10)

project(ip_filter VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Boost REQUIRED COMPONENTS unit_test_framework)

add_executable(ip_filter ip_filter.cpp)

add_executable(test_ip_filter test_ip_filter.cpp)
target_link_libraries(test_ip_filter PRIVATE Boost::unit_test_framework)
target_include_directories(test_ip_filter PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

enable_testing()
add_test(NAME test_ip_filter COMMAND test_ip_filter)

install(TARGETS ip_filter RUNTIME DESTINATION bin)