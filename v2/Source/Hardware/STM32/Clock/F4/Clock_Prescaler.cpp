module;

#include "Hardware/Hardware.h"


module Eos.Hardware.Clock;


using namespace eos;
using namespace eos::hardware::clock;


static_assert(platformMatch("STM32F4xxxx"));


/// ---------------------------------------------------------------------------
/// @brief    Selecciona el divisor AHB
/// @param 	  prescaler: El valor a asignar.
///
void Clock_Prescaler<Prescaler_Type::f4>::setAHBPrescaler(
	AHBPrescaler prescaler) {

	auto CFGR = RCC->CFGR;
	Bits::clear(CFGR, RCC_CFGR_HPRE_Msk);
	Bits::set(CFGR, (static_cast<UInt32>(prescaler) << RCC_CFGR_HPRE_Pos) & RCC_CFGR_HPRE_Msk);
	RCC->CFGR = CFGR;
}


/// ---------------------------------------------------------------------------
/// @brief    Selecciona el divisor APB1
/// @param 	  prescaler: El valor a asignar.
///
void Clock_Prescaler<Prescaler_Type::f4>::setAPB1Prescaler(
	APBPrescaler prescaler) {

	auto CFGR = RCC->CFGR;
	Bits::clear(CFGR, RCC_CFGR_PPRE1_Msk);
	Bits::set(CFGR, (static_cast<UInt32>(prescaler) << RCC_CFGR_PPRE1_Pos) & RCC_CFGR_PPRE1_Msk);
	RCC->CFGR = CFGR;
}


/// ---------------------------------------------------------------------------
/// @brief    Selecciona el divisor APB2
/// @param 	  prescaler: El valor a asignar.
///
void Clock_Prescaler<Prescaler_Type::f4>::setAPB2Prescaler(
	APBPrescaler prescaler) {

	auto CFGR = RCC->CFGR;
	Bits::clear(CFGR, RCC_CFGR_PPRE2_Msk);
	Bits::set(CFGR, (static_cast<UInt32>(prescaler) << RCC_CFGR_PPRE2_Pos) & RCC_CFGR_PPRE2_Msk);
	RCC->CFGR = CFGR;
}
