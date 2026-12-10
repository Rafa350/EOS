target_sources(${TARGET_NAME}
    PUBLIC FILE_SET CXX_MODULES FILES
        DigInput.cppm
)

target_sources(${TARGET_NAME}
    PUBLIC
        DigInput_Service.cpp
        DigInput_Input.cpp
)
