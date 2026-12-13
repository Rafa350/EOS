if(EOS_DISPLAY_DRIVER STREQUAL "ILI9341")
    add_subdirectory("ILI9341")

elseif(EOS_DISPLAY_DRIVER STREQUAL "ILI9341LTDC")
    if(EOS_PLATFORM_NAME MATCHES "STM32F429")
        add_subdirectory("ILI9341")
        add_subdirectory("ILI9341LTDC")
    else()
        message("Driver 'ILI9341LTDC' no esta soportado en esta plataforma.")
    endif()

elseif(EOS_DISPLAY_DRIVER STREQUAL "KS0108")
    add_subdirectory("KS0108")

elseif(EOS_DISPLAY_DRIVER STREQUAL "RGBLTDC")
    if(EOS_PLATFORM_NAME MATCHES "STM32429")
        add_subdirectory("RGBLTDC")
    else()
        message("Driver 'RGBLTDC' no esta soportado en esta plataforma.")
    endif()

elseif(EOS_DISPLAY_DRIVER STREQUAL "SSD1306")
    add_subdirectory("SSD1306")

elseif(EOS_DISPLAY_DRIVER STREQUAL "SSD1327")
    add_subdirectory("SSD1327")

elseif(EOS_DISPLAY_DRIVER STREQUAL "ST7565")
    add_subdirectory("ST7565")

endif()
