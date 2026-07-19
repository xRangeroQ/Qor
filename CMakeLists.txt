cmake_minimum_required(VERSION 3.15)
set(CMAKE_CXX_STANDARD 23)
project(Qor)

file(GLOB_RECURSE SOURCES DEPENDS 
    Source/Include/*.cpp
    Source/Include/*/*.cpp
)

add_executable(qor Source/core.cpp ${SOURCES})
set_target_properties(qor PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/Test)
target_link_options(qor PRIVATE -static)