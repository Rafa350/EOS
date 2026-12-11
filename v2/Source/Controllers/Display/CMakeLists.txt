target_sources(${TARGET_NAME}
    PUBLIC FILE_SET CXX_MODULES FILES
        DisplayDriver.cppm
    PUBLIC
        DisplayDriver_Buffer.cpp
)

add_subdirectory("Drivers")
add_subdirectory("Buffers")
