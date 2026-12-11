target_sources(${TARGET_NAME}
    PUBLIC FILE_SET CXX_MODULES FILES
        DriverUART.cppm
    PUBLIC
        DriverUART_Driver.cpp
        DriverUART_DriverDMA.cpp
)
