target_sources(${TARGET_NAME}
    PUBLIC FILE_SET CXX_MODULES FILES
        AppApplication.cpp
        AppHardware.cpp
)

target_sources(${TARGET_NAME}
    PUBLIC
        AppMain.cpp
        AppBitmap.c
)

add_subdirectory("STM32F4")
add_subdirectory("Services")
