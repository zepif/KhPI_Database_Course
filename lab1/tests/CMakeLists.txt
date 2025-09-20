cmake_minimum_required(VERSION 3.16)

set(TEST_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/test_repository.cpp
    ${CMAKE_SOURCE_DIR}/../src/stl_ticket_repository.cpp
)

add_executable(ticket_tests ${TEST_SOURCES})
target_include_directories(ticket_tests PRIVATE ${CMAKE_SOURCE_DIR}/../inc)
target_compile_definitions(ticket_tests PRIVATE UNIT_TESTS)
