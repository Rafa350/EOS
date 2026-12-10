target_sources(${TARGET_NAME}
    PUBLIC FILE_SET CXX_MODULES
    BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}
    FILES
        Bits.cpp
        Callbacks.cpp
        Concepts.cpp
        Events.cpp
        Math.cppm
        Platform.cppm
        Result.cpp
        Toolchain.cppm
        Types.cppm
)

add_subdirectory("Hardware")
add_subdirectory("Controllers")
add_subdirectory("Services")
add_subdirectory("StartUp")
add_subdirectory("System")
