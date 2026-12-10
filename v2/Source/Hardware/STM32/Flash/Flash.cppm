module;

#include "hardware.h"


export module Eos.Hardware.Flash;

import Eos.Bits;
import Eos.Hardware.Regs;
import Eos.Platform;
import Eos.Types;


namespace eos::hardware::flash::internal {

    // ---------------------------------
    // Traits depenents de la plataforma
    //
    enum class Latency_Type1 { fl0, fl1, fl2 };
    enum class Latency_Type2 { fl0, fl1, fl2, fl3, fl4, fl5, fl6, fl7};
    using Latency_G0xx = Latency_Type1;
    using Latency_F4xx = Latency_Type2;


    template <PlatformID platformId_>
    struct PlatformTraitsX;

    template <>
    struct PlatformTraitsX<PlatformID::STM32_F429_ZI> {
        using Latency = Latency_F4xx;
    };

    template <>
    struct PlatformTraitsX<PlatformID::STM32_G0B1_RE> {
        using Latency = Latency_G0xx;
    };

    using PlatformTraits = PlatformTraitsX<Platform::id>;
}


export namespace eos::hardware::flash {

    class Flash final: private StaticClass<Flash> {
        public:
            using Latency = internal::PlatformTraits::Latency;

            static void setLatency(Latency latency);
            [[nodiscard]] static Latency getLatency();
            [[nodiscard]] static UInt32  getKbSize();

            static void enablePrefetch();
            static void disablePrefetch();
    };
}


using namespace eos;
using namespace eos::hardware::flash;


/// ---------------------------------------------------------------------------
/// @brief    Obte el valor de la latencia.
/// @return   El resultat.
///
Flash::Latency Flash::getLatency() {

    auto value = (FLASH->ACR & FLASH_ACR_LATENCY_Msk) >> FLASH_ACR_LATENCY_Pos;
    return static_cast<Latency>(value);
}


/// ---------------------------------------------------------------------------
/// @brief    Habilita pre-fetch.
///
void Flash::enablePrefetch() {

    Bits::set(FLASH->ACR, FLASH_ACR_PRFTEN);
}


/// ---------------------------------------------------------------------------
/// @brief    Desabilita pre-fetch.
///
void Flash::disablePrefetch() {

    Bits::clear(FLASH->ACR, FLASH_ACR_PRFTEN);
}


/// ---------------------------------------------------------------------------
/// @brief    Obte el tamany de la flash en Kbytes.
/// @return   El resultst.
///
UInt32 Flash::getKbSize() {

	return Reg32<FLASHSIZE_BASE + 0>::read();
}
