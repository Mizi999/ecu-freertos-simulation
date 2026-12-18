cmake_minimum_required(VERSION 3.16)
project(ecu_freertos C)

set(CMAKE_C_STANDARD 11)

set(FREERTOS_DIR ${CMAKE_SOURCE_DIR}/FreeRTOS-Kernel)

include_directories(
    ${CMAKE_SOURCE_DIR}/inc
    ${FREERTOS_DIR}/include
    ${FREERTOS_DIR}/portable/ThirdParty/GCC/Posix
)

add_executable(ecu_sim
    src/main.c
    src/data_store.c
    src/diag.c
    src/control_task.c
    src/sensor_task.c
    src/watchdog.c
    ${FREERTOS_DIR}/tasks.c
    ${FREERTOS_DIR}/queue.c
    ${FREERTOS_DIR}/list.c
    ${FREERTOS_DIR}/timers.c
    ${FREERTOS_DIR}/event_groups.c
    ${FREERTOS_DIR}/portable/ThirdParty/GCC/Posix/port.c
    ${FREERTOS_DIR}/portable/ThirdParty/GCC/Posix/utils/wait_for_event.c
    ${FREERTOS_DIR}/portable/MemMang/heap_4.c
)

target_compile_options(ecu_sim PRIVATE -Wall -Wextra)
target_link_libraries(ecu_sim PRIVATE pthread)
