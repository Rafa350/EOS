module;

#include "hardware.h"


module Eos.Hardware.Clock;


using namespace eos;
using namespace eos::hardware::clock;
using namespace eos::hardware::clock::internal;


static_assert(platformCheck("STM32G0B1xx"));


/// ---------------------------------------------------------------------------
/// @brief    Habilita el rellotge HSI48
///
void Clock_HSI48<HSI48_Type::standard>::enableHSI48() {

    Bits::set(RCC->CR, RCC_CR_HSI48ON);
	while (!isHSI48Enabled())
		continue;
}


/// ---------------------------------------------------------------------------
/// @brief    Desabilita el rellotge HSI48
///
void Clock_HSI48<HSI48_Type::standard>::disableHSI48() {

	Bits::clear(RCC->CR, RCC_CR_HSI48ON);
	while (isHSI48Enabled())
		continue;
}


/// ---------------------------------------------------------------------------
/// @brief    Comprova si el rellotge HSI48 esta habilitat.
/// @return   True si esta habilitat.
///
bool Clock_HSI48<HSI48_Type::standard>::isHSI48Enabled() {

	return Bits::isSet(RCC->CR, RCC_CR_HSI48ON);
}
