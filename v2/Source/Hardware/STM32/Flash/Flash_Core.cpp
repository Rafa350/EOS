module;

#include "Hardware/Hardware.h"


module Eos.Hardware.Flash;


using namespace eos;
using namespace eos::hardware::flash;


/// ---------------------------------------------------------------------------
/// @brief    Asigna el valor de la latencia.
/// @param    latency: El valor a asignar.
///
void Flash::setLatency(
    Latency latency) {

    auto value = static_cast<UInt32>(latency);

	auto ACR = FLASH->ACR;
	if (((ACR & FLASH_ACR_LATENCY_Msk) >> FLASH_ACR_LATENCY_Pos) != value) {

		Bits::clear(ACR, FLASH_ACR_LATENCY_Msk);
		Bits::set(ACR, (value << FLASH_ACR_LATENCY_Pos) & FLASH_ACR_LATENCY_Msk);
		FLASH->ACR = ACR;

        // Espera que el canvi sigui efectiu
        //
		while ((FLASH->ACR & FLASH_ACR_LATENCY_Msk) != (value << FLASH_ACR_LATENCY_Pos))
			continue;
    }
}
