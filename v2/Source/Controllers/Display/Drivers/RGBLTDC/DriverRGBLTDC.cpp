export module Eos.Controllers.Display.Drivers.RGBLTDC;

import Eos.Controllers.Display;
import Eos.Controllers.Display.Buffers.Color;
import Eos.Hardware.GPIO;
import Eos.Hardware.LTDC;
import Eos.System.Graphics.Color;
import Eos.System.Graphics.ColorDefinitions;
import Eos.Types;


using namespace eos::hardware::gpio;
using namespace eos::hardware::ltdc;


export namespace eos {

	class DisplayDriver_RGBLTDC: public DisplayDriver {
		private:
            LTDCDevice * const _devLTDC;
			LTDCLayerDevice * const _devLTDCLayer;
			PinDevice * const _pinLCDE;
			PinDevice * const _pinBKE;
    		DisplayBuffer *_displayBuffer;
    		DisplayBuffer *_workBuffer;

            void initializeGPIO();

		public:
    		DisplayDriver_RGBLTDC(
    			LTDCDevice *devLTDC, LTDCLayerDevice *devLTDCLayer,
				PinDevice *pinLCDE, PinDevice *pinBKE,
				DisplayBuffer *buffer1, DisplayBuffer *buffer2);

            void initialize() override;
            void deinitialize() override;

            void enable() override;
            void disable() override;

            inline Int16 getWidth() const override { return _displayBuffer->getWidth(); }
            inline Int16 getHeight() const override { return _displayBuffer->getHeight(); }
            inline Int16 getMaxX() const override { return _displayBuffer->getMaxX(); }
            inline Int16 getMaxY() const override { return _displayBuffer->getMaxY(); }

            void clear(Color color) override;

            void setPixel(Int16 x, Int16 y, Color color) override;
            void setHPixels(Int16 x, Int16 y, Int16 size, Color color) override;
            void setVPixels(Int16 x, Int16 y, Int16 size, Color color) override;
            void setPixels(Int16 x, Int16 y, Int16 width, Int16 height, Color color) override;
            void setPixels(Int16 x, Int16 y, Int16 width, Int16 height, const Color *colors, Int16 colorPitch) override;
            void setPixels(Int16 x, Int16 y, Int16 width, Int16 height, const void *colors, ColorFormat colorFormat, Int16 colorPitch) override;

            void refresh() override;
    };
}
