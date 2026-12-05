target_sources(${TARGET_NAME}
    PUBLIC FILE_SET CXX_MODULES FILES
        Pin.cpp
)

add_subdirectory("GPIO")
add_subdirectory("ISO808")
