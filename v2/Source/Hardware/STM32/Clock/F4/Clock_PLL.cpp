module;

#include "hardware.h"


module Eos.Hardware.Clock;


using namespace eos;
using namespace eos::hardware::clock;
using namespace eos::hardware::clock::internal;


static_assert(platformCheck("STM32F4xxxx"));


/// ---------------------------------------------------------------------------
/// @brief    Activa el PLL
///
void Clock_PLL<PLL_Type::f4>::enablePLL() {

	Bits::set(RCC->CR, RCC_CR_PLLON);
	while (!Bits::isSet(RCC->CR, RCC_CR_PLLRDY))
		continue;
}


/// ---------------------------------------------------------------------------
/// @brief    Desactiva el PLL
///
void Clock_PLL<PLL_Type::f4>::disablePLL() {

	Bits::clear(RCC->CR, RCC_CR_PLLON);
	while (Bits::isSet(RCC->CR, RCC_CR_PLLRDY))
		continue;
}


/// ---------------------------------------------------------------------------
/// @brief    Comprova si el PLL esta actiu.
/// @return   True si esta actiu, false en cas contrari.
///
bool Clock_PLL<PLL_Type::f4>::isPLLEnabled() {

    return (Bits::isSet(RCC->CR, RCC_CR_PLLON) &&
    		Bits::isSet(RCC->CR, RCC_CR_PLLRDY));
}


/// ---------------------------------------------------------------------------
/// @brief    Habilita el PLLSAI
///
void Clock_PLL<PLL_Type::f4>::enablePLLSAI() {

	Bits::set(RCC->CFGR, RCC_CR_PLLSAION);
	while (!isPLLSAIEnabled())
		continue;
}


/// ---------------------------------------------------------------------------
/// @brief    Desabilita el PLLSAI
///
void Clock_PLL<PLL_Type::f4>::disablePLLSAI() {

	Bits::clear(RCC->CFGR, RCC_CR_PLLSAION);
	while (isPLLSAIEnabled())
		continue;
}


/// ---------------------------------------------------------------------------
/// @brief    Comprova si el PLLSAI esta actiu.
/// @return   True si esta actiu, false en cas contrari.
///
bool Clock_PLL<PLL_Type::f4>::isPLLSAIEnabled() {

	return Bits::isSet(RCC->CR, RCC_CR_PLLSAIRDY);
}


/// ---------------------------------------------------------------------------
/// @brief    Configura el PLL
/// @param    sorce: El rellotge.
/// @param    multiplier: Factor de multiplicacio (N)
/// @param    divider: Factor de divisio (M)
/// @param    divP: Factor de divisio de la sortida P
/// @param    divQ: Factor de divisio de la sortida Q
/// @return   True si tot es correcte, false en cas contrari.
///
bool Clock_PLL<PLL_Type::f4>::configurePLL(
	PLLsource source,
	UInt32 multiplier,
	UInt32 divider,
	PLLPdivider divP,
	PLLQdivider divQ) {

	if (divider < 2 || divider > 63 || multiplier < 50 || multiplier > 432)
		return false;

	if (isPLLEnabled())
		return false;

    auto PLLCFGR = RCC->PLLCFGR;

    Bits::clear(PLLCFGR, RCC_PLLCFGR_PLLSRC | RCC_PLLCFGR_PLLM | RCC_PLLCFGR_PLLN);
	switch (source) {
		case PLLsource::hsi:
            if (!Bits::isSet(RCC->CR, RCC_CR_HSION))
                return false;
            Bits::set(PLLCFGR, (UInt32) RCC_PLLCFGR_PLLSRC_HSI);
			break;

		case PLLsource::hse:
			if (!Bits::isSet(RCC->CR, RCC_CR_HSERDY))
				return false;
			Bits::set(PLLCFGR, RCC_PLLCFGR_PLLSRC_HSE);
			break;
	}
	Bits::set(PLLCFGR, (divider << RCC_PLLCFGR_PLLM_Pos) & RCC_PLLCFGR_PLLM_Msk);
	Bits::set(PLLCFGR, (multiplier << RCC_PLLCFGR_PLLN_Pos) & RCC_PLLCFGR_PLLN_Msk);

	// Configura el divisor P
	//
	Bits::clear(PLLCFGR, RCC_PLLCFGR_PLLP);
	Bits::set(PLLCFGR, ((UInt32) divP << RCC_PLLCFGR_PLLP_Pos) & RCC_PLLCFGR_PLLP_Msk);

	// Configura el divisor Q
	//
	Bits::clear(PLLCFGR, RCC_PLLCFGR_PLLQ);
	Bits::set(PLLCFGR, ((2 + (UInt32) divQ) << RCC_PLLCFGR_PLLQ_Pos) & RCC_PLLCFGR_PLLQ_Msk);

	RCC->PLLCFGR = PLLCFGR;

	return true;
}


/// ---------------------------------------------------------------------------
/// @brief    Configura el PLLSAI
/// @param    multiplier: Factor de multiplicacio (N)
/// @param    divQ: Factor de divisio de la sortida Q
/// @param    divR: Factor de divisio de la sortida R
/// @return   True si tot es correcte, false en cas contrari.
///
bool Clock_PLL<PLL_Type::f4>::configurePLLSAI(
	UInt32 multiplier,
	PLLQdivider divQ,
	PLLRdivider divR) {

	if (multiplier < 50 || multiplier > 432)
		return false;

	if (isPLLSAIEnabled())
		return false;

	auto PLLSAICFGR = RCC->PLLSAICFGR;

	Bits::clear(PLLSAICFGR, RCC_PLLSAICFGR_PLLSAIN);
	Bits::set(PLLSAICFGR,  (multiplier << RCC_PLLSAICFGR_PLLSAIN_Pos) & RCC_PLLSAICFGR_PLLSAIN_Msk);

	// Configura el divisor Q
	//
	Bits::clear(PLLSAICFGR, RCC_PLLSAICFGR_PLLSAIQ);
	Bits::set(PLLSAICFGR, ((2 + (uint32_t) divQ) << RCC_PLLSAICFGR_PLLSAIQ_Pos) & RCC_PLLSAICFGR_PLLSAIQ_Msk);

	// Configura el divisor R
	//
	Bits::clear(PLLSAICFGR, RCC_PLLSAICFGR_PLLSAIR);
	Bits::set(PLLSAICFGR, ((2 + (uint32_t) divQ) << RCC_PLLSAICFGR_PLLSAIR_Pos) & RCC_PLLSAICFGR_PLLSAIR_Msk);

	RCC->PLLSAICFGR = PLLSAICFGR;

	return true;
}
