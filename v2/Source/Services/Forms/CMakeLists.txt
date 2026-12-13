target_sources(${TARGET_NAME}
    PUBLIC FILE_SET CXX_MODULES FILES
        Forms.cppm
        InputVisual.cppm
        PropertyObserver.cppm
        Visual.cppm
    PUBLIC
        Forms_Control.cpp
        Forms_Form.cpp
        Forms_Service.cpp
)

add_subdirectory("Controls")
