add_subdirectory("CLI")

if(EOS_USE_DISPLAY)
    add_subdirectory("Display")
endif()

add_subdirectory("EEPROM")
add_subdirectory("Pin")

if(EOS_USE_SERIAL)
    add_subdirectory("Serial")
endif()

add_subdirectory("TTY")
