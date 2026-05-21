cmake_minimum_required(VERSION 3.16)
project(tracker_host_tests C)
set(CMAKE_C_STANDARD 11)

set(REPO_ROOT ${CMAKE_SOURCE_DIR}/..)

include_directories(
    ${REPO_ROOT}/firmware/stm32/Core/Inc
    ${CMAKE_SOURCE_DIR}/stubs
    ${CMAKE_SOURCE_DIR}/unity/src
)

add_definitions(-DHOST_TEST)

# UART frame tests
add_executable(test_uart_frame
    test_uart_frame.c
    ${REPO_ROOT}/firmware/stm32/Core/Src/protocol/uart_frame.c
    unity/src/unity.c
)

# Classifier decision-tree tests (no FFT dependency)
add_executable(test_classifier
    test_classifier.c
    ${REPO_ROOT}/firmware/stm32/Core/Src/classifier/motion_classifier.c
    unity/src/unity.c
)

enable_testing()
add_test(NAME uart_frame COMMAND test_uart_frame)
add_test(NAME classifier  COMMAND test_classifier)
