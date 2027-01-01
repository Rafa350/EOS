module;

#include "Hardware/Hardware.h"


module Eos.Hardware.LTDC;


using namespace eos;
using namespace eos::hardware::ltdc;


LTDCDevice LTDCDevice::_instance;


/// ---------------------------------------------------------------------------
/// @brief    Constructor.
///
LTDCDevice::LTDCDevice():
    _ltdc {reinterpret_cast<LTDC_TypeDef*>(LTDC_BASE)} {
}


/// ---------------------------------------------------------------------------
/// @brief    Activa el dispositiu.
///
void LTDCDevice::activate() {

	Bits::set(RCC->APB2ENR, RCC_APB2ENR_LTDCEN);
	__DSB();
}


/// ---------------------------------------------------------------------------
/// @brief    Desactiva el dispositiu.
///
void LTDCDevice::deactivate() {

	Bits::clear(RCC->APB2ENR, RCC_APB2ENR_LTDCEN);
}


/// ---------------------------------------------------------------------------
/// @brief    Inicialitza el dispositiu.
///
void LTDCDevice::initialize(
	UInt32 width,
	UInt32 height,
	UInt32 hSync,
	UInt32 vSync,
	UInt32 hBP,
	UInt32 vBP,
	UInt32 hFP,
	UInt32 vFP) {

	activate();
	disable();

	// Configura el registre SSCR (Sinchronization Size Configuration Register)
	//
	UInt32 SSCR = _ltdc->SSCR;
	SSCR &= ~(LTDC_SSCR_HSW | LTDC_SSCR_VSH);
	SSCR |= ((hSync - 1) << LTDC_SSCR_HSW_Pos) & LTDC_SSCR_HSW;
	SSCR |= ((vSync - 1) << LTDC_SSCR_VSH_Pos) & LTDC_SSCR_VSH;
	_ltdc->SSCR = SSCR;

	// Configura el registre BPCR (Back Porch Configuration Register)
	//
	UInt32 BPCR = _ltdc->BPCR;
	BPCR &= ~(LTDC_BPCR_AVBP | LTDC_BPCR_AHBP);
	BPCR |= ((hSync + hBP - 1) << LTDC_BPCR_AHBP_Pos) & LTDC_BPCR_AHBP;
	BPCR |= ((vSync + vBP - 1) << LTDC_BPCR_AVBP_Pos) & LTDC_BPCR_AVBP;
	_ltdc->BPCR = BPCR;

	// Configura el registre AWCR (Active Width Configuration Register)
	// -AAW = HSYNC + HBP + WIDTH - 1
	// -AAH = VSYNC + VBP + HEIGHT - 1
	//
	UInt32 AWCR = _ltdc->AWCR;
	AWCR &= ~(LTDC_AWCR_AAW | LTDC_AWCR_AAH);
	AWCR |= ((hSync + hBP + width - 1) << LTDC_AWCR_AAW_Pos) & LTDC_AWCR_AAW;
	AWCR |= ((vSync + vBP + height - 1) << LTDC_AWCR_AAH_Pos) & LTDC_AWCR_AAH;
	_ltdc->AWCR = AWCR;

	// Configura el registre TWCR (Total Width Configuration Register)
	// -TOTALW = HSYNC + HBP + WIDTH + HFP - 1
	// -TOTALH = VSYNC + VBP + HEIGHT + VFP - 1
	//
	UInt32 TWCR = _ltdc->TWCR;
	TWCR &= ~(LTDC_TWCR_TOTALH | LTDC_TWCR_TOTALW);
	TWCR |= ((hSync + hBP + width + hFP - 1) << LTDC_TWCR_TOTALW_Pos) & LTDC_TWCR_TOTALW;
	TWCR |= ((vSync + vBP + height + vFP - 1) << LTDC_TWCR_TOTALH_Pos) & LTDC_TWCR_TOTALH;
	_ltdc->TWCR = TWCR;
}


/// ---------------------------------------------------------------------------
/// @brief    Desinicialitza el dispositiu.
///
void LTDCDevice::deinitialize() {

	disable();
	deactivate();
}


/// ---------------------------------------------------------------------------
/// @brief    Selecciona el color sde fons.
/// @param    rgb: El color en formar RGB888
///
void LTDCDevice::setBackgroundColor(
	UInt32 rgb) {

	// Configura el registre BCCR (Back Color Configuration Register)
	//
	UInt32 BCCR = _ltdc->BCCR;
	BCCR &= ~(LTDC_BCCR_BCRED | LTDC_BCCR_BCGREEN | LTDC_BCCR_BCBLUE);
	BCCR |= ((rgb & 0x00FF0000) >> 16) << LTDC_BCCR_BCRED_Pos;
	BCCR |= ((rgb & 0x0000FF00) >> 8) << LTDC_BCCR_BCGREEN_Pos;
	BCCR |= (rgb & 0x000000FF) << LTDC_BCCR_BCBLUE_Pos;
	_ltdc->BCCR = BCCR;
}


/// ---------------------------------------------------------------------------
/// @brief    Refresca la pantalla
///
void LTDCDevice::reload() {

	// Si el LTDC no esta actiu, fa una actualitzacio immediata
	//
	if ((_ltdc->GCR & LTDC_GCR_LTDCEN) == 0)
		Bits::set(_ltdc->SRCR, LTDC_SRCR_IMR);

	// En cas contrari, fa l'actualitzacio durant la sincronitzacio
	// vertical, i espera que finalitzi.
	//
	else {
		Bits::set(_ltdc->SRCR, LTDC_SRCR_VBR);
		while ((_ltdc->CDSR & LTDC_CDSR_VSYNCS) != 0)
			continue;
		while ((_ltdc->CDSR & LTDC_CDSR_VSYNCS) == 0)
			continue;
	}
}


/// ---------------------------------------------------------------------------
/// @brief    Procesa les interrupcions.
///
void LTDCDevice::interruptService() {

}
