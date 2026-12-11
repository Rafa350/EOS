module Eos.Controllers.Serial.UART;


using namespace eos;


/// ---------------------------------------------------------------------------
/// @brief    Constructor.
/// @param    devUART: El dispositiu uart a utilitzar.
///
SerialDriver_UART::SerialDriver_UART(
	UARTDevice *devUART):

	_devUART {devUART},
	_devUART_notificationEvent {*this, &SerialDriver_UART::devUART_notificationEventHandler} {
}


/// ---------------------------------------------------------------------------
/// @brief    Procesa la inicialitzacio del driver.
/// \return   True si tot es correcte.
///
bool SerialDriver_UART::onInitialize() {

	_devUART->enableNotificationEvent(_devUART_notificationEvent);

    return true;
}


/// ---------------------------------------------------------------------------
/// @brief    Procesa la desinicialitzacio del driver.
/// \return   True si tot es correcte.
///
bool SerialDriver_UART::onDeinitialize() {

	_devUART->disableNotificationEvent();

    return true;
}


/// ---------------------------------------------------------------------------
/// @brief    Procesa la transmissio de dades.
/// @param    buffer: El buffer de dades.
/// @param    length: Nombre de bytes a transmetre.
/// \return   True si tot es correcte.
///
bool SerialDriver_UART::onTransmit(
	const UInt8 *buffer,
	UInt32 length) {

    return _devUART->transmit_IRQ(buffer, length).isOk();
}


/// ---------------------------------------------------------------------------
/// @brief    Procesa la recepcio de dades.
/// @param    buffer: El buffer de dades.
/// @param    bufferSize: El tamany en bytes del buffer de dades.
/// \return   True si tot es correcte.
///
bool SerialDriver_UART::onReceive(
	UInt8 *buffer,
	UInt32 bufferSize) {

	return _devUART->receive_IRQ(buffer, bufferSize).isOk();
}


/// ---------------------------------------------------------------------------
/// @brief    Aborta l'operacio en curs.
/// \return   True si tot es correcte.
///
bool SerialDriver_UART::onAbort() {

	switch (getState()) {
		case State::receiving:
			return _devUART->abortReception().isOk();

		case State::transmiting:
			return _devUART->abortTransmission().isOk();

		default:
			return false;
	}
}


/// ---------------------------------------------------------------------------
/// @brief    Reb les notificacions del UART
/// @param    sender: El remitent.
/// @param    args: Parametres del event.
///
void SerialDriver_UART::devUART_notificationEventHandler(
	UARTDevice *sender,
	UARTDevice::NotificationEventArgs *args) {

	switch (args->id) {

		// Notificacio del final de la transmissio
		//
		case UARTDevice::NotificationID::txCompleted:
		    notifyTxCompleted(args->txCompleted.length, args->irq);
			break;

    	// Notificacio del final de la recepcio
		//
		case UARTDevice::NotificationID::rxCompleted:
		    notifyRxCompleted(args->rxCompleted.length, args->irq);
			break;

    	// Notificacio un error en la comunicacio
		//
		case UARTDevice::NotificationID::error:
			break;

    	// Notificacio nula
		//
		case UARTDevice::NotificationID::null:
			break;
	}
}
