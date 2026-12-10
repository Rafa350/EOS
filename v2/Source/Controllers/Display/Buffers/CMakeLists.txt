if(EOS_DISPLAY_BUFFER STREQUAL "Color")
    target_sources(${TARGET_NAME}
        PUBLIC FILE_SET CXX_MODULES FILES
            BufferColor.cpp
    )

elseif(EOS_DISPLAY_BUFFER STREQUAL "ColorDMA2D")
    if(EOS_PLATFORM_NAME MATCHES "STM32429")
        target_sources(${TARGET_NAME}
            PUBLIC FILE_SET CXX_MODULES FILES
                BufferColorDMA2D.cpp
        )
    else()
        message("El buffer 'ColorDMA2D' no esta soportado en esta plataforma")
    endif()

elseif(EOS_DISPLAY_BUFFER STREQUAL "L1")
    target_sources(${TARGET_NAME}
        PUBLIC FILE_SET CXX_MODULES FILES
            BufferL1.cpp
)

elseif(EOS_DISPLAY_BUFFER STREQUAL "L4")
    target_sources(${TARGET_NAME}
        PUBLIC FILE_SET CXX_MODULES FILES
            BufferL4.cpp
)

endif()
