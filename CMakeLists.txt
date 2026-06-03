cmake_minimum_required(VERSION 3.10)
project(example C)

set(CMAKE_C_STANDARD 11)

# 头文件路径
include_directories(${CMAKE_SOURCE_DIR}/inc)

# 自动收集 src/ 目录下所有 .c 源文件
file(GLOB SRC src/*.c)

# 生成可执行文件
add_executable(main ${SRC})
