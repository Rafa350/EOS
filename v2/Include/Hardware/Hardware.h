#pragma once

#include "Platform.h"


#if defined(EOS_PLATFORM_PIC32MX) || \
    defined(EOS_PLATFORM_PIC32MZ)
    #include "PIC32/hardware.h"

#elif defined(EOS_PLATFORM_STM32)
	#include "STM32/hardware.h"

#else
	#error "Unknown platform"

#endif
