cmake_minimum_required(VERSION 3.10.0)
project(xengine VERSION 0.1.0 LANGUAGES C CXX)


# 设置C++标准
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_executable(xengine
main.cpp 
login.cpp
)
#add_executable(xengine main2.cpp)
# 指定目标的头文件目录
target_include_directories(xengine PRIVATE C:/Users/panjuxiu/Desktop/c++/xengine/include)





target_link_libraries(xengine PRIVATE  
C:/Users/panjuxiu/Desktop/c++/xengine/lib/hv.lib
)
target_compile_options(xengine PRIVATE /std:c++20)
