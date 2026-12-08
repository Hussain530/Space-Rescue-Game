cmake_minimum_required(VERSION 3.10)
project(SpaceRescue CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

file(GLOB SOURCES ${CMAKE_SOURCE_DIR}/src/*.cpp)
add_executable(SpaceRescue ${SOURCES})
target_link_libraries(SpaceRescue sfml-graphics sfml-window sfml-system)

add_custom_command(TARGET SpaceRescue POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:SpaceRescue>/assets)
