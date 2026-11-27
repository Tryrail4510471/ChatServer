# cmake最低需要的版本
cmake_minimum_required(VERSION 3.0)
project(main)

# 设置编译选项
set(CMAKE_CXX_FLAGS &{CMAKE_CXX_FLAGS} -g)
# 配置头文件路径include
# include_directories()
# 配置库文件路径link
# link_directories()

# 设置需要编译的源文件列表
set(SRC_LIST muduo_server.cpp)
# 把.指定路径下的所有源文件名字放入变量名SRC_LIST里面
# aux_source_directory(. SRC_LIST)

# 表示生产可执行文件server, 有src_list变量所定义的源文件编译而来
add_executable(server ${SRC_LIST})
# 表示server这个目程序, 需要连接三个库文件
target_Link_libraries(server muduo_net muduo_base pthread)