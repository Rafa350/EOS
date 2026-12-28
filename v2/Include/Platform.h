#pragma once
#ifndef __eosPlatform__
#define __eosPlatform__


#ifndef EOS_TOOLCHAIN_DETECTED
#include "Toolchain.h"
#endif


// Microchip XC32 compiler
#if (EOS_TOOLCHAIN_DETECTED == 1) && \
	defined(EOS_TOOLCHAIN_XC32)

    #define EOS_PLATFORM_PIC32

	#if defined(__32MX460F512L__)
        #define EOS_PLATFORM_PIC32MX
        #define EOS_PLATFORM_PIC32MX4
        #define EOS_PLATFORM_PIC32MX460F512L
    #elif defined(__32MX795F512L__)
        #define EOS_PLATFORM_PIC32MX
        #define EOS_PLATFORM_PIC32MX7
        #define EOS_PLATFORM_PIC32MX795F512L
    #else
        #error "Unknown PIC32 processor"
    #endif
    #define EOS_PLATFORM_DETECTED 1


// GNU/STM32 compiler
#elif (EOS_TOOLCHAIN_DETECTED == 1) && \
	  defined(EOS_TOOLCHAIN_GNU)

    #define EOS_PLATFORM_STM32

    // STM32G030xx
    #if defined(EOS_PLATFORM_STM32G030J6)
        #define EOS_PLATFORM_STM32G0
        #define EOS_PLATFORM_STM32G030
        #define EOS_PLATFORM_ID STM32_G030_J6
    #elif defined(EOS_PLATFORM_STM32G030F6)
        #define EOS_PLATFORM_STM32G0
        #define EOS_PLATFORM_STM32G030
        #define EOS_PLATFORM_ID STM32_G030_F6
    #elif defined(EOS_PLATFORM_STM32G030K6)
        #define EOS_PLATFORM_STM32G0
        #define EOS_PLATFORM_STM32G030
        #define EOS_PLATFORM_ID STM32_G030_K6
    #elif defined(EOS_PLATFORM_STM32G030K8)
        #define EOS_PLATFORM_STM32G0
        #define EOS_PLATFORM_STM32G030
        #define EOS_PLATFORM_STM32G030K8
    #elif defined(EOS_PLATFORM_STM32G030C6)
        #define EOS_PLATFORM_STM32G0
        #define EOS_PLATFORM_STM32G030
        #define EOS_PLATFORM_STM32G030C6
    #elif defined(EOS_PLATFORM_STM32G030C8)
        #define EOS_PLATFORM_STM32G0
        #define EOS_PLATFORM_STM32G030
        #define EOS_PLATFORM_STM32G030C8

    // STM32G031xx
    #elif defined(EOS_PLATFORM_STM32G031J6)
        #define EOS_PLATFORM_STM32G0
        #define EOS_PLATFORM_STM32G031
        #define EOS_PLATFORM_ID STM32_G031_J6
    #elif defined(EOS_PLATFORM_STM32G031F6)
        #define EOS_PLATFORM_STM32G0
        #define EOS_PLATFORM_STM32G031
        #define EOS_PLATFORM_ID STM32_G031_F6
    #elif defined(EOS_PLATFORM_STM32G031K8)
        #define EOS_PLATFORM_STM32G0
        #define EOS_PLATFORM_STM32G031
        #define EOS_PLATFORM_ID STM32_G031_K8

    // STM32G051xx
    #elif defined(EOS_PLATFORM_STM32G051C8)
        #define EOS_PLATFORM_STM32G0
        #define EOS_PLATFORM_STM32G051
        #define EOS_PLATFORM_ID STM32_G051_C8
    #elif defined(EOS_PLATFORM_STM32G051K8)
        #define EOS_PLATFORM_STM32G0
        #define EOS_PLATFORM_STM32G051
        #define EOS_PLATFORM_ID STM32_G051_K8

    // STM32G071xx
    #elif defined(EOS_PLATFORM_STM32G071K8)
        #define EOS_PLATFORM_STM32G0
        #define EOS_PLATFORM_STM32G071
        #define EOS_PLATFORM_ID STM32_G071_K8
    #elif defined(EOS_PLATFORM_STM32G071KB)
        #define EOS_PLATFORM_STM32G0
        #define EOS_PLATFORM_STM32G071
        #define EOS_PLATFORM_ID STM32_G071_KB
    #elif defined(EOS_PLATFORM_STM32G071C8)
        #define EOS_PLATFORM_STM32G0
        #define EOS_PLATFORM_STM32G071
        #define EOS_PLATFORM_ID STM32_G071_C8
    #elif defined(EOS_PLATFORM_STM32G071CB)
        #define EOS_PLATFORM_STM32G0
        #define EOS_PLATFORM_STM32G071
        #define EOS_PLATFORM_ID STM32_G071_CB
    #elif defined(EOS_PLATFORM_STM32G071R8)
        #define EOS_PLATFORM_STM32G0
        #define EOS_PLATFORM_STM32G071
        #define EOS_PLATFORM_ID STM32_G071_R8
    #elif defined(EOS_PLATFORM_STM32G071RB)
        #define EOS_PLATFORM_STM32G0
        #define EOS_PLATFORM_STM32G071
        #define EOS_PLATFORM_ID STM32_G071_RB

	// STM32G0B1xx
    #elif defined(EOS_PLATFORM_STM32G0B1RE)
        #define EOS_PLATFORM_STM32G0
        #define EOS_PLATFORM_STM32G0B1
        #define EOS_PLATFORM_ID STM32_G0B1_RE

	// STM32F030xx
	#elif defined(STM32F030R8)
        #define EOS_PLATFORM_STM32F0
        #define EOS_PLATFORM_STM32F030
        #define EOS_PLATFORM_STM32F030R8
    #elif defined(STM32F030RC)
        #define EOS_PLATFORM_STM32F0
        #define EOS_PLATFORM_STM32F030
        #define EOS_PLATFORM_STM32F030RC

    // STM32F103xx
    #elif defined(STM32F103xx)
        #define EOS_PLATFORM_STM32F1
        #define EOS_PLATFORM_STM32F103

    // STM32F429xx
    #elif defined(EOS_PLATFORM_STM32F429ZI)
        #define EOS_PLATFORM_STM32F4
        #define EOS_PLATFORM_STM32F429
        #define EOS_PLATFORM_ID STM32_F429_ZI

    // STM32F746xx
    #elif defined(EOS_PLATFORM_STM32F746NG)
        #define EOS_PLATFORM_STM32F7
        #define EOS_PLATFORM_STM32F746
        #define EOS_PLATFORM_ID STM32_F746_NG

    // STM32F769xx
    #elif defined(STM32F769xx)
        #define EOS_PLATFORM_STM32F7
        #define EOS_PLATFORM_STM32F769

    #else
        #error "Unknown STM32 processor"
    #endif

	#define EOS_PLATFORM_DETECTED 1


// GNU/MSP432 compiler
#elif (EOS_TOOLCHAIN_DETECTED == 1) && \
	  defined(EOS_TOOLCHAIN_GNU) && \
	  defined(MSP432)

    #define EOS_PLATFORM_MSP432
	#define EOS_PLATFORM_DETECTED 1


// GNU/MINGW compiler
#elif (EOS_TOOLCHAIN_DETECTED == 1) && \
	  defined(EOS_TOOLCHAIN_GNU) && \
	  (defined(__MINGW32__) || defined(__MINGW64__))

    #define EOS_PLATFORM_DOS
    #define EOS_PLATFORM_WINDOWS
	#define EOS_PLATFORM_DETECTED 1


// MSC compiler
#elif (EOS_TOOLCHAIN_DETECTED == 1) && \
	  defined(EOS_TOOLCHAIN_MVC)

    #define EOS_PLATFORM_DOS
	#define EOS_PLATFORM_WINDOWS
	#define EOS_PLATFORM_DETECTED 1


#else
	#define EOS_PLATFORM_DETECTED 0
#endif

/*
#ifdef __cplusplus
namespace eos {
	namespace build {

		enum class PlatformID {

			// PIC32MX4xxxFxxx
            pic32mx460f512l,

			// STM32F0xx
			stm32f030r8,

			// STM32F429xx
			stm32f429zi,

			// STM32F7446xx
			stm32f746ng,

			// STM32G031xx
			stm32g031k8,

			// STM32G071xx
			stm32g071c8,
			stm32g071cb,
			stm32g071k8,
			stm32g071kb,
			stm32g071r8,
			stm32g071rb,

			// STM32G0B1xx
			stm32g0B1re
		};

		struct Platform {
#if defined(EOS_PLATFORM_PIC32MX460F512L)
            static constexpr PlatformID platformId = PlatformID::pic32mx460f512l;
#elif defined(EOS_PLATFORM_STM32F030R8)
            static constexpr PlatformID platformId = PlatformID::stm32f030r8;
#elif defined(EOS_PLATFORM_STM32F429ZI)
			static constexpr PlatformID platformId = PlatformID::stm32f429zi;
#elif defined(EOS_PLATFORM_STM32F746NG)
			static constexpr PlatformID platformId = PlatformID::stm32f746ng;
#elif defined(EOS_PLATFORM_STM32G031K8)
			static constexpr PlatformID platformId = PlatformID::stm32g031k8;
#elif defined(EOS_PLATFORM_STM32G071K8)
			static constexpr PlatformID platformId = PlatformID::stm32g071k8;
#elif defined(EOS_PLATFORM_STM32G071KB)
			static constexpr PlatformID platformId = PlatformID::stm32g071kb;
#elif defined(EOS_PLATFORM_STM32G071R8)
			static constexpr PlatformID platformId = PlatformID::stm32g071r8;
#elif defined(EOS_PLATFORM_STM32G071RB)
			static constexpr PlatformID platformId = PlatformID::stm32g071rb;
#elif defined(EOS_PLATFORM_STM32G0B1RE)
			static constexpr PlatformID platformId = PlatformID::stm32g0B1re;
#else
	#error "Unkonwn platform"
#endif

		};
	}
}
#endif
*/

#endif // __eosPlatform__
