module;

#include "Hardware/Hardware.h"


module Eos.Hardware.Clock;


using namespace eos;
using namespace eos::hardware::clock;


static_assert(platformMatch("STM32F4xxxx"));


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
/// @brief    Configura el VCO dels PLL.
/// @param    sorce: El rellotge.
/// @param    divider: Factor de divisio (M)
/// @return   True si tot es correcte, false en cas contrari.
/// @remarks  El disisor cal seleccionar un valor que doni una frequencia
///           d'entrada al VCO de 1MHz a 2MHz.
///           El PLL ha d'estar deshabilitat abans de cridar a aquest metode.
///
bool Clock_PLL<PLL_Type::f4>::configureVCO(
	PLLsource source,
	UInt32 divider) {

	if ((divider < 2) || (divider > 63))
		return false;

	if (isPLLEnabled())
		return false;

    auto PLLCFGR = RCC->PLLCFGR;

    Bits::clear(PLLCFGR, RCC_PLLCFGR_PLLSRC);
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

    Bits::clear(PLLCFGR, RCC_PLLCFGR_PLLM);
	Bits::set(PLLCFGR, (divider << RCC_PLLCFGR_PLLM_Pos) & RCC_PLLCFGR_PLLM_Msk);

	RCC->PLLCFGR = PLLCFGR;

	return true;
}


/// ---------------------------------------------------------------------------
/// @brief    Configura el PLL
/// @param    multiplier: Factor de multiplicacio (N)
/// @param    divP: Factor de divisio de la sortida P
/// @param    divQ: Factor de divisio de la sortida Q
/// @param    divR: Factor de divisio de la sortida R
/// @return   True si tot es correcte, false en cas contrari.
/// @remarks  El PLL ha d'estar deshabilitat abans de cridar a aquest metode.
///
bool Clock_PLL<PLL_Type::f4>::configurePLL(
	UInt32 multiplier,
	PLLPdivider divP,
	PLLQdivider divQ,
	PLLRdivider divR) {

	if ((multiplier < 50) || (multiplier > 432))
		return false;

	if (isPLLEnabled())
		return false;

    auto PLLCFGR = RCC->PLLCFGR;

	// Configura el multiplicador N
	//
	Bits::clear(PLLCFGR, RCC_PLLCFGR_PLLN_Msk);
	Bits::set(PLLCFGR, (multiplier << RCC_PLLCFGR_PLLN_Pos) & RCC_PLLCFGR_PLLN_Msk);

	// Configura el divisor P
	//
	Bits::clear(PLLCFGR, RCC_PLLCFGR_PLLP_Msk);
	Bits::set(PLLCFGR, (static_cast<UInt32>(divP) << RCC_PLLCFGR_PLLP_Pos) & RCC_PLLCFGR_PLLP_Msk);

	// Configura el divisor Q
	//
	Bits::clear(PLLCFGR, RCC_PLLCFGR_PLLQ_Msk);
	Bits::set(PLLCFGR, (static_cast<UInt32>(divQ) << RCC_PLLCFGR_PLLQ_Pos) & RCC_PLLCFGR_PLLQ_Msk);

	// Configura el divisor R
	//
#ifdef RCC_PLLCFGPLLR
	Bits::clear(PLLCFGR, RCC_PLLCFGR_PLLR_Msk);
	Bits::set(PLLCFGR, (static_cast<UInt32>(divR) << RCC_PLLCFGR_PLLR_Pos) & RCC_PLLCFGR_PLLR_Msk);
#endif

	RCC->PLLCFGR = PLLCFGR;

	return true;
}


/// ---------------------------------------------------------------------------
/// @brief    Configura el PLLSAI
/// @param    multiplier: Factor de multiplicacio (N)
/// @param    divP: Factor de divisio de la sortida P
/// @param    divQ: Factor de divisio de la sortida Q
/// @param    divR: Factor de divisio de la sortida R
/// @return   True si tot es correcte, false en cas contrari.
/// @remarks  El PLL ha d'estar deshabilitat abans de cridar a aquest metode.
///
bool Clock_PLL<PLL_Type::f4>::configurePLLSAI(
	UInt32 multiplier,
	PLLSAIPdivider divP,
	PLLSAIQdivider divQ,
	PLLSAIRdivider divR) {

	if (multiplier < 50 || multiplier > 432)
		return false;

	if (isPLLSAIEnabled())
		return false;

	auto PLLSAICFGR = RCC->PLLSAICFGR;

	// Configura el multiplicador N
	//
	Bits::clear(PLLSAICFGR, RCC_PLLSAICFGR_PLLSAIN_Msk);
	Bits::set(PLLSAICFGR,  (multiplier << RCC_PLLSAICFGR_PLLSAIN_Pos) & RCC_PLLSAICFGR_PLLSAIN_Msk);

	// Configura el divisor Q
	//
	Bits::clear(PLLSAICFGR, RCC_PLLSAICFGR_PLLSAIQ_Msk);
	Bits::set(PLLSAICFGR, (static_cast<UInt32>(divQ) << RCC_PLLSAICFGR_PLLSAIQ_Pos) & RCC_PLLSAICFGR_PLLSAIQ_Msk);

	// Configura el divisor R
	//
	Bits::clear(PLLSAICFGR, RCC_PLLSAICFGR_PLLSAIR_Msk);
	Bits::set(PLLSAICFGR, (static_cast<UInt32>(divR) << RCC_PLLSAICFGR_PLLSAIR_Pos) & RCC_PLLSAICFGR_PLLSAIR_Msk);

	RCC->PLLSAICFGR = PLLSAICFGR;

	return true;
}


/// ---------------------------------------------------------------------------
/// @brief    Configura els post divisors de PLLSAI
/// @param    divQ: Factor de divisio de la sortida Q
/// @param    divR: Factor de divisio de la sortida R
/// @return   True si tot es correcte, false en cas contrari.
/// @remarks  El PLL ha d'estar deshabilitat abans de cridar a aquest metode.
///
bool Clock_PLL<PLL_Type::f4>::configurePLLSAIPostDividers(
	PLLSAIQPostDivider divQ,
	PLLSAIRPostDivider divR) {

	if (isPLLSAIEnabled())
		return false;

	// Configura el post divisor Q
	//
	Bits::modify(RCC->DCKCFGR,
		RCC_DCKCFGR_PLLSAIDIVQ_Msk,
		(static_cast<UInt32>(divQ) << RCC_DCKCFGR_PLLSAIDIVQ_Pos) & RCC_DCKCFGR_PLLSAIDIVQ_Msk);

	// Configura el post divisor R
	//
	Bits::modify(RCC->DCKCFGR,
		RCC_DCKCFGR_PLLSAIDIVR_Msk,
		(static_cast<UInt32>(divR) << RCC_DCKCFGR_PLLSAIDIVR_Pos) & RCC_DCKCFGR_PLLSAIDIVR_Msk);

	return true;
}
