target_sources(${TARGET_NAME}
    PUBLIC FILE_SET CXX_MODULES FILES
        CriticalSection.cppm
        HeapAllocator.cppm
        Kernel.cppm
        Queue.cppm
        Semaphore.cppm
        Task.cppm
        Timer.cppm
)

target_sources(${TARGET_NAME}
    PUBLIC
        RTOSHooks.cpp
)

target_sources(${TARGET_NAME}
    PUBLIC
        ${LIB_DIR}/FreeRTOS/list.c
        ${LIB_DIR}/FreeRTOS/queue.c
        ${LIB_DIR}/FreeRTOS/tasks.c
        ${LIB_DIR}/FreeRTOS/timers.c
        ${LIB_DIR}/FreeRTOS/portable/MemMang/heap_1.c
)

if(EOS_PLATFORM_NAME MATCHES "^STM32F4")
    target_sources(${TARGET_NAME}
        PUBLIC
            ${LIB_DIR}/FreeRTOS/portable/GCC/ARM_CM4F/port.c
    )

elseif(EOS_PLATFORM_NAME MATCHES "^STM32G0")
    target_sources(${TARGET_NAME}
        PUBLIC
            ${LIB_DIR}/FreeRTOS/portable/GCC/ARM_CM0/port.c
    )

elseif(EOS_PLATFORM_NAME MATCHES "^PIC32")

else()
    message("Unsupported platform.")

endif()
