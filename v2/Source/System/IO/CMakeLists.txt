target_sources(${TARGET_NAME}
    PUBLIC FILE_SET CXX_MODULES FILES
        stream.cpp
        stream_memory.cpp
        #stream_file.cpp
        eosFormatterText.cpp
        eosFormatterBinary.cpp
        eosParser.cpp
)

if(EOS_USE_IO_SERIAL)
    target_sources(${TARGET_NAME}
        PUBLIC FILE_SET CXX_MODULES FILES
            stream_serial.cpp
    )
endif()

target_sources(${TARGET_NAME}
    PUBLIC
        eosFormatterBinary_Reader.cpp
        eosFormatterBinary_Writer.cpp
        eosFormatterText_Writer.cpp
)
