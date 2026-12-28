if(EOS_PLATFORM_NAME MATCHES "^STM32F4")
    add_subdirectory("STM32F4")

elseif(EOS_PLATFORM_NAME MATCHES "^STM32F7")
    add_subdirectory("STM32F7")

elseif(EOS_PLATFORM_NAME MATCHES "^STM32G0")
    add_subdirectory("STM32G0")

endif()
