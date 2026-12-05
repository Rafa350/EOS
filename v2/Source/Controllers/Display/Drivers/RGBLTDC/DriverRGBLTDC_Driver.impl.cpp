module Eos.Controllers.Display.Drivers.RGBLTDC;


using namespace eos;


/// --------------------------------------------------------------------------
/// @brief    Contructor.
/// @param    devLTDC: Dispositiu LTDC.
/// @param    devLTDCLayer: Dispositiu LTDCLayer.
/// @param    pinLCDE: Pin per habilitar el controlador.
/// @param    pinBKE: Pin per habilitar la retroiluminacio.
/// @param    buffer1: Buffer d'imatge.
/// @param    buffer2: Buffer d'imatge (Si es vol doble buffer).
///
DisplayDriver_RGBLTDC::DisplayDriver_RGBLTDC(
	LTDCDevice *devLTDC,
	LTDCLayerDevice *devLTDCLayer,
	PinDevice *pinLCDE,
	PinDevice *pinBKE,
	DisplayBuffer *buffer1,
	DisplayBuffer *buffer2):

	_devLTDC {devLTDC},
	_devLTDCLayer {devLTDCLayer},
	_pinLCDE {pinLCDE},
	_pinBKE {pinBKE},
	_displayBuffer {buffer1},
	_workBuffer {buffer2 == nullptr? buffer1 : buffer2} {
}


/// --------------------------------------------------------------------------
/// @brief    Inicialitza el driver.
///
void DisplayDriver_RGBLTDC::initialize() {

	_displayBuffer->clear(Colors::black);
	if (_displayBuffer != _workBuffer)
		_workBuffer->clear(Colors::black);

	initializeGPIO();
}


/// -------------------------------------------------------------------------
/// @brief    Finalitza el driver.
///
void DisplayDriver_RGBLTDC::deinitialize() {

	disable();
}


/// --------------------------------------------------------------------------
/// @brief    Activa el display.
///
void DisplayDriver_RGBLTDC::enable() {

	_devLTDCLayer->setFrameBuffer(_displayBuffer->getBuffer());
	_devLTDCLayer->enable();

	_devLTDC->enable();
	_devLTDC->reload();

	_pinLCDE->set();
	_pinBKE->set();
}


/// --------------------------------------------------------------------------
/// @brief    Desactiva el display.
///
void DisplayDriver_RGBLTDC::disable() {

	_pinLCDE->clear();
	_pinBKE->clear();

	_devLTDC->disable();
	_devLTDCLayer->disable();
}


/// --------------------------------------------------------------------------
/// @brief    Borra la imatge.
/// @param    color: Color de borrat.
///
void DisplayDriver_RGBLTDC::clear(
	Color color) {

	_workBuffer->clear(color);
}


/// --------------------------------------------------------------------------
/// @brief    Asigna un color a un pixel.
/// @param    x: Coordinada x.
/// @param    y: Coordinada y.
/// @param    color: Color.
///
void DisplayDriver_RGBLTDC::setPixel(
	Int16 x,
	Int16 y,
	Color color) {

	_workBuffer->setPixel(x, y, color);
}


/// --------------------------------------------------------------------------
/// @brief    Asigna un color a una linia horitzontal.
/// @param    x: Coordinada x.
/// @param    y: Coordinada y.
/// @param    length: Longitut.
/// @param    color: Color.
///
void DisplayDriver_RGBLTDC::setHPixels(
	Int16 x,
	Int16 y,
	Int16 size,
	Color color) {

	_workBuffer->setPixels(x, y, size, 1, color);
}


/// --------------------------------------------------------------------------
/// @brief    Assigna un color a una linia vertical.
/// @param    x: Coordinada x.
/// @param    y: Coordinada x.
/// @param    length: Longitut de la linia.
/// @param    color: Color.
///
void DisplayDriver_RGBLTDC::setVPixels(
	Int16 x,
	Int16 y,
	Int16 size,
	Color color) {

	_workBuffer->setPixels(x, y, 1, size, color);
}


/// --------------------------------------------------------------------------
/// @brief    Asigna un color a una regio rectangular.
/// @param    x: Posicio x.
/// @param    y: Posicio y.
/// @param    width: Amplada.
/// @param    height: Alçada.
/// @param    color: Color.
///
void DisplayDriver_RGBLTDC::setPixels(
	Int16 x,
	Int16 y,
	Int16 width,
	Int16 height,
	Color color) {

	_workBuffer->setPixels(x, y, width, height, color);
}


/// --------------------------------------------------------------------------
/// @brief    Copia una regio rectangular.
/// @param    x: Posicio x.
/// @param    y: Posicio y.
/// @param    width: Amplada.
/// @param    height: Alçada.
/// @param    colors: Regio a copiar
/// @param    pitch: Pitch de la regio a copiar.
///
void DisplayDriver_RGBLTDC::setPixels(
	Int16 x,
	Int16 y,
	Int16 width,
	Int16 height,
	const Color *colors,
	Int16 colorPitch) {

	_workBuffer->setPixels(x, y, width, height, colors, colorPitch);
}


/// --------------------------------------------------------------------------
/// @brief    Copia una lliosta de pixels una regio rectangular.
/// @param    x: Posicio x de la regio.
/// @param    y: Posicio y de la regio.
/// @param    width: Amplada de la regio.
/// @param    height: Alçada de la regio.
/// @param    colors: La llista de colors.
/// @param    colorFormat: Format de la llista de colors.
/// @param    colorPitch: Pitch de la llista de colors.
///
void DisplayDriver_RGBLTDC::setPixels(
	Int16 x,
	Int16 y,
	Int16 width,
	Int16 height,
	const void *colors,
	ColorFormat colorFormat,
	Int16 colorPitch) {

	_workBuffer->setPixels(x, y, width, height, colors, colorFormat, colorPitch);
}


/// --------------------------------------------------------------------------
/// @brief Refresca la pantalla.
///
void DisplayDriver_RGBLTDC::refresh() {

	if (_workBuffer != _displayBuffer) {

		// Intercanvia els buffers
		//
		auto tmp = _displayBuffer;
		_displayBuffer = _workBuffer;
		_workBuffer = tmp;

		// Asigna l'adresa de la capa
		//
		_devLTDCLayer->setFrameBuffer(_displayBuffer->getBuffer());
		_devLTDC->reload();
	}
}


/// --------------------------------------------------------------------------
/// @brief Inicialitza el modul GPIO.
///
void DisplayDriver_RGBLTDC::initializeGPIO() {

	_pinBKE->initOutput(OutputType::pushPull, PullUpDown::none, Speed::low, false);
	_pinLCDE->initOutput(OutputType::pushPull, PullUpDown::none, Speed::low, false);
}
