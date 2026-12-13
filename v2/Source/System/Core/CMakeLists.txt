target_sources(${TARGET_NAME}
    PUBLIC FILE_SET CXX_MODULES FILES
		Core.cppm
		PoolAllocator.cppm
		Ticks.cppm
    PUBLIC
		ErrorHandler.cpp
		GlobalAlloc.cpp
)

if(EOS_RTOS_NAME MATCHES "FreeRTOS")
	add_subdirectory("FreeRTOS")
endif()
