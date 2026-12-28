# Versio minima
#
cmake_minimum_required(VERSION 4.0)

# Ruta pels includes de CMAKE
#
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/CMake/Include")


set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)
set(CMAKE_CXX_SCAN_FOR_MODULES ON)


project(DisplayDemo LANGUAGES C CXX ASM)
set(TARGET_NAME "DisplayDemo")

set(ROOT_DIR ${CMAKE_SOURCE_DIR})
set(EOS_DIR ${ROOT_DIR}/Libraries/EOS/Source)
set(LIB_DIR ${ROOT_DIR}/Libraries/EOS/Library/STM32F4)
set(LNK_DIR ${ROOT_DIR}/Linker)


# Parametres de compilacio especifics de la CPU
#
set(CPU_PARAMETERS
    -mthumb
    -mcpu=cortex-m4
    -mfpu=fpv4-sp-d16
    -mfloat-abi=hard
)


# Target per empaquetar opcions de compilacio
#
add_library(cpu_component INTERFACE)
target_compile_options(cpu_component INTERFACE
    ${CPU_PARAMETERS}
    $<$<CONFIG:Release>:-Os -g0>
    $<$<CONFIG:Debug>:-Og -g3 -ggdb>
    -ffunction-sections
    -fdata-sections
    -Wall
    -Wno-switch
    -fstack-usage
)
target_link_options(cpu_component INTERFACE
    ${CPU_PARAMETERS}
)


# Opcions del EOS i de l'aplicacio
#
include("EosConfig")
include("AppConfig")
include("STM32_HAL")
include("STM32F429I_Discovery")


add_executable(${TARGET_NAME})

add_subdirectory("Application")
add_subdirectory("Libraries")


target_compile_options(${TARGET_NAME} PRIVATE
    ${CPU_PARAMETERS}
    $<$<CONFIG:Release>:
        -Os
        -g0
    >
    $<$<CONFIG:Debug>:
        -Og
        -g3
        -ggdb
    >
    -c
    -ffunction-sections
    -fdata-sections
    -Wall
    -Wno-switch
    -fstack-usage
)

target_compile_definitions(${TARGET_NAME} PRIVATE
    HARDWARE_STM32F429I_DISC1
    BUILD_ILI9341_SPI
    EOS_NO_INCLUDE_BOARD
    STM32F4
    STM32F429xx
    $<$<CONFIG:Debug>:EOS_DEBUG>
    EOS_PLATFORM_${EOS_PLATFORM_NAME}
    EOS_TOOLCHAIN_${EOS_TOOLCHAIN_NAME}
    EOS_COLOR_FORMAT=${EOS_COLOR_FORMAT}
)

set(LINKER_SCRIPT ${LNK_DIR}/${EOS_PLATFORM_NAME}_FLASH.ld)
set_property(TARGET ${TARGET_NAME} APPEND PROPERTY LINK_DEPENDS "${LINKER_SCRIPT}")
target_link_options(${TARGET_NAME} PRIVATE
    ${CPU_PARAMETERS}
    -T${LINKER_SCRIPT}
    -Wl,--cref
    -Wl,-Map=${TARGET_NAME}.map
    -Wl,--gc-sections
    -static
    --specs=nosys.specs
)

target_include_directories(${TARGET_NAME} PRIVATE
    Application/Include
    Application/Include/STM32F4
    Libraries/EOS/Source/Hardware
    Libraries/EOS/Include
    ${LIB_DIR}/CMSIS_DEVICE/Include
    ${LIB_DIR}/CMSIS_CORE/Include
    ${LIB_DIR}/BSP/STM32F429I-Discovery
    ${LIB_DIR}/FreeRTOS/Include
    ${LIB_DIR}/FreeRTOS/portable/GCC/ARM_CM4F
    ${LIB_DIR}/FreeRTOS/CMSIS_RTOS_V2
)
target_sources(${TARGET_NAME} PRIVATE
    Application/Source/System/syscalls.c
    Application/Source/System/sysmem.c
    Application/Source/System/system_stm32f4xx.c
    ${LIB_DIR}/CMSIS_DEVICE/Source/Templates/gcc/startup_stm32f429xx.s
)
target_link_libraries(${TARGET_NAME} PUBLIC stm32hal_component)
target_link_libraries(${TARGET_NAME} PUBLIC bsp_component)
target_link_libraries(${TARGET_NAME} PUBLIC cpu_component)


add_custom_command(TARGET ${PROJECT_NAME}
    POST_BUILD
        COMMAND ${CMAKE_CXX_FILT}
            < ${PROJECT_NAME}.map
            > ${PROJECT_NAME}-demangled.map
)

add_custom_command(TARGET ${TARGET_NAME}
    POST_BUILD
        COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${TARGET_NAME}>
)
