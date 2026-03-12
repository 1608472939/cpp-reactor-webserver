# 声明要求的 cmake 最低版本
cmake_minimum_required(VERSION 3.10)

# 声明我们的项目名称和使用的语言
project(MyWebServer CXX)

# 设置 C++ 标准为 C++14
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 告诉编译器去哪里找我们的头文件 (.h 文件)
include_directories(${CMAKE_SOURCE_DIR}/include)

# 收集 src 目录下所有的 .cpp 文件
file(GLOB SOURCES "src/*.cpp")

# 告诉 CMake，把这些源文件编译成一个叫 server 的可执行程序
add_executable(server ${SOURCES})

# 链接多线程库（虽然我们现在是单线程，但后续加入线程池会用到）
target_link_libraries(server pthread)