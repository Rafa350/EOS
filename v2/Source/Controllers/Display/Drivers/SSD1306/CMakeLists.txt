target_sources(${TARGET_NAME}
    PUBLIC FILE_SET CXX_MODULES FILES
        DriverSSD1306.cppm
    PUBLIC
        DriverSSD1306_Driver.cpp
        DriverSSD1306_Device.cpp
        DriverSSD1306_DeviceSPI.cpp
        DriverSSD1306_DeviceSPIDMA.cpp
)
