cmake_minimum_required(VERSION 3.15)
project(Bienso_app)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

set(SOURCES
    src/main.cpp 
    src/PlateDetector.cpp 
)

add_executable(Bienso_app ${SOURCES})

target_include_directories(Bienso_app PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(Bienso_app PRIVATE ${OpenCV_INCLUDE_DIRS})