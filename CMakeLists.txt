cmake_minimum_required(VERSION 3.5)
project(ObjectDetection)

set(CMAKE_CXX_STANDARD 11)

find_package(OpenCV REQUIRED)

add_executable(ObjectDetection main.cpp)
target_link_libraries(ObjectDetection ${OpenCV_LIBS})

install(TARGETS ObjectDetection RUNTIME DESTINATION bin)
