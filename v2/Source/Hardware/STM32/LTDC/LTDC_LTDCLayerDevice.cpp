module;

#include "Hardware/Hardware.h"


module Eos.Hardware.LTDC;


using namespace eos;
using namespace eos::hardware::ltdc;


/// ---------------------------------------------------------------------------
/// @brief    Constructor.
/// @param    layerAddr: L'adresa dels registres de hardware.
///
LTDCLayerDevice::LTDCLayerDevice(
	UInt32 layerAddr):

	_layer {reinterpret_cast<LTDC_Layer_TypeDef*>(layerAddr)} {

}


/// ---------------------------------------------------------------------------
/// @brief    Defineix la finestra de visualitzacio.
/// @param 	  x: Coordinada X.
/// @param    y: Coordinada Y.
/// @param    width: Amplada.
/// @param    height: Alçada.
///
void LTDCLayerDevice::setWindow(
	Int16 x,
	Int16 y,
	Int16 width,
	Int16 height) {

    LTDC_TypeDef *_ltdc = reinterpret_cast<LTDC_TypeDef*>(LTDC_BASE);

	// Configura Lx_WHPCR (Window Horizontal Position Configuration Register)
	// -Tamany horitzontal de la finestra
	//
	UInt32 ahbp = (_ltdc->BPCR & LTDC_BPCR_AHBP) >> LTDC_BPCR_AHBP_Pos;
	UInt32 whpcr = _layer->WHPCR;
	whpcr &= ~(LTDC_LxWHPCR_WHSTPOS | LTDC_LxWHPCR_WHSPPOS);
	whpcr |= ((ahbp + x + 1) << LTDC_LxWHPCR_WHSTPOS_Pos) & LTDC_LxWHPCR_WHSTPOS;
	whpcr |= ((ahbp + width - x) << LTDC_LxWHPCR_WHSPPOS_Pos) & LTDC_LxWHPCR_WHSPPOS;
	_layer->WHPCR = whpcr;

	// Configura Lx_WHPCR (Window Vertical Position Configuration Register)
	// -Tamany vertical de la finestra
	//
	UInt32 avbp = (_ltdc->BPCR & LTDC_BPCR_AVBP) >> LTDC_BPCR_AVBP_Pos;
	UInt32 wvpcr = _layer->WVPCR;
	wvpcr &= ~(LTDC_LxWVPCR_WVSTPOS | LTDC_LxWVPCR_WVSPPOS);
	wvpcr |= ((avbp + y + 1) << LTDC_LxWVPCR_WVSTPOS_Pos) & LTDC_LxWVPCR_WVSTPOS;
	wvpcr |= ((avbp + height - y) << LTDC_LxWVPCR_WVSPPOS_Pos) & LTDC_LxWVPCR_WVSPPOS;
	_layer->WVPCR = wvpcr;
}


/// ---------------------------------------------------------------------------
/// @brief    Selecciona el format de video.
/// @param    format: El format.
/// @param    width: L'amplada.
/// @param    pitch: El pitch.
/// @param    lines: Nombre de linies.
///
void LTDCLayerDevice::setFrameFormat(
	PixelFormat format,
	Int16 width,
	Int16 pitch,
	Int16 lines) {

	// Configura Lx_PFCR (Pixel Format Configuration Register)
	// -Format de color del buffer d'imatge.
	//
	UInt32 pfcr = _layer->PFCR;
	pfcr &= ~(0b111 << LTDC_LxPFCR_PF_Pos);
	pfcr |= (UInt32(format) & 0b111) << LTDC_LxPFCR_PF_Pos;
	_layer->PFCR = pfcr;

	// Configura Lx_CFBLR (Color Frame Buffer Length Register)
	// -Longitut de la linia en bytes.
	//
	UInt32 cfblr = _layer->CFBLR;
	cfblr &= ~(LTDC_LxCFBLR_CFBLL | LTDC_LxCFBLR_CFBP);
	cfblr |= (pitch & 0x1FFF) << LTDC_LxCFBLR_CFBP_Pos;
	cfblr |= ((width + 3) & 0x1FFF) << LTDC_LxCFBLR_CFBLL_Pos;
	_layer->CFBLR = cfblr;

	// Configura Lx_CFBLNR (Color Frame Buffer Line Number Register)
	//
	UInt32 cfblnr = _layer->CFBLNR;
	cfblnr  &= ~(LTDC_LxCFBLNR_CFBLNBR);
	cfblnr |= lines & LTDC_LxCFBLNR_CFBLNBR;
	_layer->CFBLNR = cfblnr;
}


/// ---------------------------------------------------------------------------
/// @brief    Asigna el buffer de la capa.
/// @param    buffer: El buffer. Si es null, es desactiva la capa.
///
void LTDCLayerDevice::setFrameBuffer(
	void *buffer) {

	if (buffer == nullptr)
		disable();
	else
		_layer->CFBAR = (UInt32)buffer;
}


/// ---------------------------------------------------------------------------
/// @brief    Asigna i activa la taula de colors (Valid per L8, AL44 i AL88)
/// @param    table: La taula de colors en format RGB888. Si es null,
///                  es desactiva.
///
void LTDCLayerDevice::setCLUTTable(
	UInt32 *rgb) {

    LTDC_TypeDef *_ltdc = reinterpret_cast<LTDC_TypeDef*>(LTDC_BASE);

    if ((_layer->CR & LTDC_LxCR_LEN) == 0) {
		if (rgb == nullptr)
			Bits::clear(_layer->CR, LTDC_LxCR_CLUTEN);
		else {
			for (UInt32 i = 0; i < 256; i++)
				_layer->CLUTWR = (i << LTDC_LxCLUTWR_CLUTADD_Pos) | (*rgb++ & 0x00FFFFFF);
			Bits::set(_layer->CR, LTDC_LxCR_CLUTEN);
		}

		Bits::set(_ltdc->SRCR, LTDC_SRCR_IMR);
	}
}


/// ---------------------------------------------------------------------------
/// @brief Desactiva la taula de colors.
///
void LTDCLayerDevice::disableCLUTTable() {

	Bits::clear(_layer->CR, LTDC_LxCR_CLUTEN);
}


/// ---------------------------------------------------------------------------
/// @brief    Asigna el color per defecte.
/// @param    argb: El color en format ARGB8888
///
void LTDCLayerDevice::setDefaultColor(
	UInt32 argb) {

	// Configura Lx_DCCR (Default Color Configuration Register)
	// -Color per defecte
	//
	UInt32 dccr = _layer->DCCR;
	dccr &= ~(LTDC_LxDCCR_DCALPHA | LTDC_LxDCCR_DCRED | LTDC_LxDCCR_DCGREEN | LTDC_LxDCCR_DCBLUE);
	dccr |= ((argb & 0xFF000000) >> 24) << LTDC_LxDCCR_DCALPHA_Pos;
	dccr |= ((argb & 0x00FF0000) >> 16) << LTDC_LxDCCR_DCRED_Pos;
	dccr |= ((argb & 0x0000FF00) >> 8) << LTDC_LxDCCR_DCGREEN_Pos;
	dccr |= (argb & 0x000000FF) << LTDC_LxDCCR_DCBLUE_Pos;
	_layer->DCCR = dccr;
}


/// ---------------------------------------------------------------------------
/// @brief    Asigna el valor ALPHA.
/// @param    a: El valor.
///
void LTDCLayerDevice::setConstantAlpha(
	uint8_t a) {

	_layer->CACR = a;
}


/// ---------------------------------------------------------------------------
/// @brief    Asigna el color croma i l'activa.
/// @param    rgb: El color en format RGB888
///
void LTDCLayerDevice::setKeyColor(
	UInt32 rgb) {

	// Configura Lx_CKCR (Color Key Configuration Register)
	// -Color clau per croma e
	//
	UInt32 ckcr = _layer->CKCR;
	ckcr &= ~(LTDC_LxCKCR_CKRED | LTDC_LxCKCR_CKGREEN | LTDC_LxCKCR_CKBLUE);
	ckcr |= ((rgb & 0x00FF0000) >> 16) << LTDC_LxCKCR_CKRED_Pos;
	ckcr |= ((rgb & 0x0000FF00) >> 8) << LTDC_LxCKCR_CKGREEN_Pos;
	ckcr |= (rgb & 0x000000FF) << LTDC_LxCKCR_CKBLUE_Pos;
	_layer->CKCR = ckcr;

	// Activa el color croma
	//
	_layer->CR |= LTDC_LxCR_COLKEN;
}


/// ---------------------------------------------------------------------------
/// @brief    Desactiva el color croma.
///
void LTDCLayerDevice::disableKeyColor() {

	_layer->CR &= ~LTDC_LxCR_COLKEN;
}
