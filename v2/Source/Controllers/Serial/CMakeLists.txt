target_sources(${TARGET_NAME}
    PUBLIC FILE_SET CXX_MODULES FILES
        SerialDriver.cppm
)

add_subdirectory("SPI")
add_subdirectory("UART")
