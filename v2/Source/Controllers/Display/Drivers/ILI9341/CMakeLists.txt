target_sources(${TARGET_NAME}
    PUBLIC FILE_SET CXX_MODULES FILES
        DriverILI9341.cppm
    PUBLIC
        DriverILI9341_Driver.cpp
        DriverILI9341_Device.cpp
        DriverILI9341_DeviceSPI.cpp
)
