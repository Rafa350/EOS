target_sources(${TARGET_NAME}
    PUBLIC FILE_SET CXX_MODULES FILES
        DigOutput.cppm
)

target_sources(${TARGET_NAME}
    PUBLIC
        DigOutput_Service.cpp
        DigOutput_Output.cpp
)
