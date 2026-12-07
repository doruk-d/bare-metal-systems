add_library(scheduler STATIC
        src/dwt.c
        src/measure_gpio.c
        src/scheduler.c
)

target_include_directories(scheduler PUBLIC include/ ${CMAKE_SOURCE_DIR}/include)

target_link_libraries(scheduler PRIVATE regs)

add_library(handlers OBJECT
        src/systick.c
        src/context_switch.S
        src/svc.c
)

target_include_directories(handlers PUBLIC include/ ${CMAKE_SOURCE_DIR}/include)

target_link_libraries(handlers PRIVATE regs)
