cmake_minimum_required(VERSION 3.16)

project(cpp-thread-pool LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(cpp-thread-pool
    src/main.cpp
    src/ThreadPool.cpp
)

target_include_directories(cpp-thread-pool
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(cpp-thread-pool PRIVATE /W4)
else()
    target_compile_options(cpp-thread-pool PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()

find_package(Threads REQUIRED)
target_link_libraries(cpp-thread-pool PRIVATE Threads::Threads)