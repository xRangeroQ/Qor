include(FetchContent)

cmake_minimum_required(VERSION 3.15)
project(Qor)
set(CMAKE_CXX_STANDARD 23)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    Source/*.cpp
    Source/Include/*/*.cpp
)

FetchContent_Declare(
    magic_enum
    GIT_REPOSITORY https://github.com/Neargye/magic_enum.git
    GIT_TAG v0.9.7
)
FetchContent_MakeAvailable(magic_enum)

add_executable(qor ${SOURCES})
set_target_properties(qor PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/Test)

# target_compile_options(qor PRIVATE -g -O0)
target_link_libraries(qor PRIVATE magic_enum::magic_enum)
target_link_options(qor PRIVATE -static -g)
