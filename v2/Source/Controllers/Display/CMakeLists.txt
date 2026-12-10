target_sources(${TARGET_NAME}
    PUBLIC FILE_SET CXX_MODULES FILES
        Display.cppm
    PUBLIC
        Display_Buffer.cpp
)

add_subdirectory("Drivers")
add_subdirectory("Buffers")
