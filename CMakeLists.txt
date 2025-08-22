cmake_minimum_required(VERSION 3.22)
project(sand)

set(CMAKE_CXX_STANDARD 17)


add_library(glad STATIC deps/glad/src/glad.c)
target_include_directories(glad PUBLIC deps/glad/include)

add_executable(sand source/main.cpp source/sprite.cpp source/handleBlock.cpp source/chunk.cpp source/helperFuncs.cpp source/handleBlock.cpp source/editBlocks.cpp source/inventory.cpp source/land.cpp source/setup.cpp)
target_include_directories(sand PUBLIC deps)
target_include_directories(sand PUBLIC deps/glfw/include)
target_include_directories(sand PUBLIC deps/glad/include)
target_include_directories(sand PUBLIC source/headers)

target_link_libraries(sand PUBLIC glad)
target_link_libraries(sand PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/deps/glfw/lib-opengl/glfw3.lib)

