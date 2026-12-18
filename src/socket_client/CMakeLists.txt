cmake_minimum_required(VERSION 3.16)

project(OS_Chat_Synchronization C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

# Synchronization Library
add_library(sync STATIC
    src/synchronization/sync.cpp
)

target_link_libraries(sync PUBLIC Threads::Threads)

# Socket Client Library
add_library(socket_client STATIC
    src/socket_client/Client.c
)

target_include_directories(socket_client PUBLIC
    src/socket_client
)

target_link_libraries(socket_client PUBLIC
    ws2_32
)

# Socket Client Application
add_executable(client_app
    src/socket_client/main.c
)

target_link_libraries(client_app PRIVATE
    socket_client
)

# Tests
add_executable(sync_unit
    tests/sync_unit.cpp
)

target_link_libraries(sync_unit PRIVATE sync)

add_executable(sync_test
    tests/sync_test.cpp
)

target_link_libraries(sync_test PRIVATE sync)

enable_testing()

add_test(NAME sync_unit COMMAND sync_unit)
add_test(NAME sync_test COMMAND sync_test)