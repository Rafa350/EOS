module;

#include "Platform.h"

#ifndef EOS_PLATFORM_ID
    #error "Undefined EOS_PLATFORM_ID."
#endif


export module Eos.Platform;

import Eos.Types;


namespace eos {

    export enum class PlatformID {

        // PIC32MX4xxxFxxx
        PIC32MX_460F512L,

        // STM32F0xx
        STM32_F030_R8,

        // STM32F429xx
        STM32_F429_ZI,

        // STM32F7446xx
        STM32_F746_NG,

        // STM32G031xx
        STM32_G031_K8,

        // STM32G071xx
        STM32_G071_C8,
        STM32_G071_CB,
        STM32_G071_K8,
        STM32_G071_KB,
        STM32_G071_R8,
        STM32_G071_RB,

        // STM32G0B1xx
        STM32_G0B1_RE

    };


    namespace internal {

        template <PlatformID id_>
        struct PlatformTraitsX {
        };

        template <>
        struct PlatformTraitsX<PlatformID::STM32_F429_ZI> {
            static constexpr PlatformID id                 = PlatformID::STM32_F429_ZI;
            static constexpr const char *deviceName        = "STM32F429ZI";
            static constexpr const char *manufacturerName  = "ST-Microelectronics";
            static constexpr UInt32 ramSize                = 256;
            static constexpr UInt32 flashSize              = 2048;
        };

        template <>
        struct PlatformTraitsX<PlatformID::STM32_G071_RB> {
            static constexpr PlatformID id                 = PlatformID::STM32_G071_RB;
            static constexpr const char *deviceName        = "STM32G071RN";
            static constexpr const char *manufacturerName  = "ST-Microelectronics";
            static constexpr UInt32 ramSize                = 32;
            static constexpr UInt32 flashSize              = 128;
        };

        template <>
        struct PlatformTraitsX<PlatformID::STM32_G0B1_RE> {
            static constexpr PlatformID id                 = PlatformID::STM32_G0B1_RE;
            static constexpr const char *deviceName        = "STM32G0B1RE";
            static constexpr const char *manufacturerName  = "ST-Microelectronics";
            static constexpr UInt32 ramSize                = 128;
            static constexpr UInt32 flashSize              = 512;
        };
    }

    export using Platform = internal::PlatformTraitsX<PlatformID::EOS_PLATFORM_ID>;

    export consteval bool platformMatch(
        const char *s) {

        const char *p = Platform::deviceName;
        while (*p) {
            if ((*s != 'x') && (*p != *s))
                return false;
            p++;
            s++;
        }

        return true;
    }
}
