target_sources(${TARGET_NAME}
    PUBLIC FILE_SET CXX_MODULES FILES
        Forms.cpp
        InputVisual.cpp
        PropertyObserver.cpp
        Visual.cpp
    PUBLIC
        Forms_Control.impl.cpp
        Forms_Form.impl.cpp
        Forms_Service.impl.cpp
)

add_subdirectory("Controls")
