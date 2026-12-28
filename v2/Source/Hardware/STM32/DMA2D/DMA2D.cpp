module;

#include "Hardware/Hardware.h"


export module Eos.Hardware.DMA2D;

import Eos.Types;


export namespace eos::hardware::dma2d {

    class DMA2DDevice final: private NonCopyableClass {
		public:
			/// @brief Format de color d'entrada.
			/// @remarks Els valors corresponen al registre hardware. No modificar.
			///
			enum class InputColorMode {
				argb8888 = 0,
				rgb888 = 1,
				rgb565 = 2,
				argb1555 = 3,
				argb4444 = 4,
				l8 = 5,
				al44 = 6,
				al88 = 7,
				l4 = 8,
				a8 = 9,
				a4 = 10
			};

			/// @brief Format de color de sortida.
			/// @remarks Els valors corresponen al registre hardware. No modificar.
			///
			enum class OutputColorMode {
				argb8888 = 0,
				rgb888 = 1,
				rgb565 = 2,
				argb1555 = 3,
				argb4444 = 4
			};

        private:
			DMA2D_TypeDef * const _dma2d;
            static DMA2DDevice _instance;

        public:
            static constexpr DMA2DDevice *pInst = &_instance;
            static constexpr DMA2DDevice &rInst = _instance;

        private:
            DMA2DDevice();

            void activate();
            void deactivate();

        public:
            void initialize();
            void deinitialize();

            void startFill(void *ptr, UInt16 width, UInt16 height, UInt16 pitch, OutputColorMode colorMode, UInt32 color);
            void startCopy(void *ptr, UInt16 width, UInt16 height, UInt16 pitch, OutputColorMode colorMode, const void *src, UInt16 srcPitch, InputColorMode srcColorMode);
            bool waitForFinish();

            void interruptService();
            inline static void interruptHandler() {
                _instance.interruptService();
            }
    };
}
