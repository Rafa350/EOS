export module Eos.Controllers.Serial.UART;

import Eos.Controllers.Serial;
import Eos.Hardware.UART;
import Eos.Hardware.DMA;
import Eos.Types;


export namespace eos {

	class SerialDriver_UART: public SerialDriver {
		public:
			using UARTDevice = eos::hardware::uart::UARTDevice;

		protected:
			UARTDevice * const _devUART;

		private:
			UARTDevice::NotificationEvent<SerialDriver_UART> _devUART_notificationEvent;

		private:
			void devUART_notificationEventHandler(UARTDevice *sender, UARTDevice::NotificationEventArgs *args);

		protected:
            bool onInitialize() override;
            bool onDeinitialize() override;
            bool onTransmit(const UInt8 *buffer, UInt32 length) override;
            bool onReceive(UInt8 *buffer, UInt32 bufferSize) override;
            bool onAbort() override;

		public:
			SerialDriver_UART(UARTDevice *devUART);
	};

	class SerialDriver_UARTDMA: public SerialDriver_UART {
		public:
			using DMADevice = eos::hardware::dma::DMADevice;

	    private:
	        DMADevice * const _devDMAtx;
	        DMADevice * const _devDMArx;

	    private:
            bool onTransmit(const UInt8 *buffer, UInt32 length) override;
            bool onReceive(UInt8 *buffer, UInt32 bufferSize) override;

	    public:
            SerialDriver_UARTDMA(UARTDevice *devUART, DMADevice *devDMAtx, DMADevice *devDMArx);
	};
}
