module;

#include "Hardware/Hardware.h"


module Eos.Hardware.Clock;


using namespace eos;
using namespace eos::hardware::clock;


static_assert(platformMatch("STM32G0xxxx"));


/// ---------------------------------------------------------------------------
/// @brief    Selecciona el divisor AHB
/// @param 	  prescaler: El valor a asignar.
///
void Clock_Prescaler<Prescaler_Type::g0>::setAHBPrescaler(
	AHBPrescaler prescaler) {

	auto CFGR = RCC->CFGR;
	Bits::clear(CFGR, RCC_CFGR_HPRE_Msk);
	Bits::set(CFGR, (static_cast<UInt32>(prescaler) << RCC_CFGR_HPRE_Pos) & RCC_CFGR_HPRE_Msk);
	RCC->CFGR = CFGR;
}


/// ---------------------------------------------------------------------------
/// @brief    Selecciona el divisor APB
/// @param 	  prescaler: El valor a asignar.
///
void Clock_Prescaler<Prescaler_Type::g0>::setAPBPrescaler(
	APBPrescaler prescaler) {

	auto CFGR = RCC->CFGR;
	Bits::clear(CFGR, RCC_CFGR_PPRE);
	Bits::set(CFGR, (static_cast<UInt32>(prescaler) << RCC_CFGR_PPRE_Pos) & RCC_CFGR_PPRE_Msk);
	RCC->CFGR = CFGR;
}
