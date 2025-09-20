cmake_minimum_required(VERSION 3.16)
project(TicketConsoleApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(${CMAKE_SOURCE_DIR}/inc)

add_library(ticket_core STATIC
    src/stl_ticket_repository.cpp
)

target_include_directories(ticket_core PUBLIC ${CMAKE_SOURCE_DIR}/inc)

add_executable(ticket_app
    src/console_app.cpp
    src/main.cpp
)

target_link_libraries(ticket_app PRIVATE ticket_core)
