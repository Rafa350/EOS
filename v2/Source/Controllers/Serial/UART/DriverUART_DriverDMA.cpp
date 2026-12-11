module Eos.Controllers.Serial.UART;


using namespace eos;


/// ---------------------------------------------------------------------------
/// @brief    Constructor.
/// @param    devUART: El dispositiu uart a utilitzar.
///
SerialDriver_UARTDMA::SerialDriver_UARTDMA(
	UARTDevice *devUART,
	DMADevice *devDMAtx,
	DMADevice *devDMArx):

	SerialDriver_UART {devUART},
	_devDMAtx {devDMAtx},
	_devDMArx {devDMArx} {
}


/// ---------------------------------------------------------------------------
/// @brief    Transmiteix un bloc de dades de forma asincrona.
/// @param    buffer: El buffer de dades.
/// @param    bufferSize: Nombre de bytes en el buffer de dades..
///
bool SerialDriver_UARTDMA::onTransmit(
	const UInt8 *buffer,
	UInt32 bufferSize) {

    return _devUART->transmit_DMA(_devDMAtx, buffer, bufferSize).isOk();
}


/// ---------------------------------------------------------------------------
/// @brief    Reb un bloc de dades de forma asincrona.
/// @param    buffer: El buffer de dades.
/// @param    bufferSize: El tamany en bytes del buffer de dades.
///
bool SerialDriver_UARTDMA::onReceive(
	UInt8 *buffer,
	UInt32 bufferSize) {

    return _devUART->receive_IRQ(buffer, bufferSize).isOk();
}
