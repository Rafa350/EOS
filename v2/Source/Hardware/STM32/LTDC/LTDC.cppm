module;

#include "Hardware/Hardware.h"


export module Eos.Hardware.LTDC;

export import Eos.Hardware.LTDC._Types;

import Eos.Bits;
import Eos.Hardware.GPIO;
import Eos.Hardware.LTDC._LayerTraits;
import Eos.Hardware.LTDC._PinTraits;
import Eos.Types;


using namespace eos::hardware::gpio;

export namespace eos::hardware::ltdc {

    /// @brief Image format.
    ///
    enum class PixelFormat {
        argb8888 = 0,
        rgb888 = 1,
        rgb565 = 2,
        argb1555 = 3,
        argb4444 = 4,
        l8 = 5,
        al44 = 6,
        al88 = 7
    };

    /// @brief Clock divider factor.
    ///
    /*enum class ClockDivider {
        _2 = 0,
        _4 = 1,
        _8 = 2,
        _16 = 3
    };*/

    class LTDCDevice final: private NonCopyableClass {
        public:
            /// @brief Control signals pin polarity.
            //
            enum class PinPolarity {
                activeLow,
                activeHigh,
                noChange
            };

        private:
            template <internal::PinFunction pinFunction_, PortID portID_, PinID pinID_> using PinTraits = internal::PinTraits<LTDCDeviceID::ltdc, pinFunction_, portID_, pinID_>;

        private:
            LTDC_TypeDef * const _ltdc;
            static LTDCDevice _instance;

        public:
            static constexpr LTDCDevice *pInst = &_instance;
            static constexpr LTDCDevice &rInst = _instance;

        private:
            LTDCDevice();
            void activate();
            void deactivate();
            void interruptService();

        public:
            void initialize(UInt32 width, UInt32 height, UInt32 hSync, UInt32 vSync, UInt32 hBP, UInt32 vBP, UInt32 hFP, UInt32 vFP);
            void deinitialize();

            template <typename pin_, PinPolarity polarity_ = PinPolarity::noChange>
            void initPinHSYNC();

            template <typename pin_, PinPolarity polarity_ = PinPolarity::noChange>
            void initPinVSYNC();

            template <typename pin_, PinPolarity polarity_ = PinPolarity::noChange>
            void initPinPC();

            template <typename pin_, PinPolarity polarity_ = PinPolarity::noChange>
            void initPinDE();

            template <typename pinR2_, typename pinR3_, typename pinR4_, typename pinR5_, typename pinR6_, typename pinR7_>
            void initPinRX();

            template <typename pinR0_, typename pinR1_, typename pinR2_, typename pinR3_, typename pinR4_, typename pinR5_, typename pinR6_, typename pinR7_>
            void initPinRX();

            template <typename pinG2_, typename pinG3_, typename pinG4_, typename pinG5_, typename pinG6_, typename pinG7_>
            void initPinGX();

            template <typename pinG0_, typename pinG1_, typename pinG2_, typename pinG3_, typename pinG4_, typename pinG5_, typename pinG6_, typename pinG7_>
            void initPinGX();

            template <typename pinB2_, typename pinB3_, typename pinB4_, typename pinB5_, typename pinB6_, typename pinB7_>
            void initPinBX();

            template <typename pinB0_, typename pinB1_, typename pinB2_, typename pinB3_, typename pinB4_, typename pinB5_, typename pinB6_, typename pinB7_>
            void initPinBX();

            void enable() const{
                Bits::set(_ltdc->GCR, LTDC_GCR_LTDCEN);
            }
            void disable() const {
                Bits::clear(_ltdc->GCR, LTDC_GCR_LTDCEN);
            }

            void setBackgroundColor(UInt32 rgb);
            void reload();

            inline static void interruptHandler() {
                _instance.interruptService();
            }
    };

    class LTDCLayerDevice: private NonCopyableClass {
        private:
            LTDC_Layer_TypeDef * const _layer;

        protected:
            LTDCLayerDevice(UInt32 layerAddr);

        public:
            inline void enable() {
                Bits::set(_layer->CR, LTDC_LxCR_LEN);
            }
            inline void disable() {
                Bits::clear(_layer->CR, LTDC_LxCR_LEN);
            }

            void setWindow(Int16 x, Int16 y, Int16 width, Int16 height);
            void setFrameFormat(PixelFormat format, Int16 width, Int16 pitch, Int16 lines);
            void setFrameBuffer(void *buffer);
            void setConstantAlpha(uint8_t a);
            void setDefaultColor(UInt32 argb);
            void setCLUTTable(UInt32 *rgb);
            void disableCLUTTable();
            void setKeyColor(UInt32 rgb);
            void disableKeyColor();
    };


    template <LTDCLayerID layerID_>
    class LTDCLayerDeviceX final: public LTDCLayerDevice {
        private:
            using LayerTraits = internal::LayerTraits<layerID_>;

        private:
            static constexpr UInt32 _layerAddr = LayerTraits::layerAddr;
            static LTDCLayerDeviceX _instance;

        public:
            static constexpr LTDCLayerDeviceX *pInst = &_instance;
            static constexpr LTDCLayerDeviceX &rInst = _instance;

        private:
            LTDCLayerDeviceX():
                LTDCLayerDevice(_layerAddr) {
            }
    };
    template <LTDCLayerID layerID_>
    LTDCLayerDeviceX<layerID_> LTDCLayerDeviceX<layerID_>::_instance;

    using LTDCLayerDevice1 = LTDCLayerDeviceX<LTDCLayerID::layer1>;
    using LTDCLayerDevice2 = LTDCLayerDeviceX<LTDCLayerID::layer2>;
}


using namespace eos;
using namespace eos::hardware::gpio;
using namespace eos::hardware::ltdc;


/// ---------------------------------------------------------------------------
/// @brief    Configura el pin HSYNC
/// @tparam   pin_: El pin.
/// @tparam   polarity_: La polaritat.
///
template <typename pin_, LTDCDevice::PinPolarity polarity_>
void LTDCDevice::initPinHSYNC() {

    auto value = PinTraits<internal::PinFunction::hsync, pin_::portID, pin_::pinID>::value;
    GPIOPin<pin_::portID, pin_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, value);

    if constexpr (polarity_ == PinPolarity::activeHigh)
        Bits::set(_ltdc->GCR, LTDC_GCR_HSPOL);
    else if constexpr (polarity_ == PinPolarity::activeLow)
        Bits::clear(_ltdc->GCR, LTDC_GCR_HSPOL);
}


/// ---------------------------------------------------------------------------
/// @brief    Configura el pin VSYNC
/// @tparam   pin_: El pin.
/// @tparam   polarity_: La polaritat.
///
template <typename pin_, LTDCDevice::PinPolarity polarity_>
void LTDCDevice::initPinVSYNC() {

    auto value = PinTraits<internal::PinFunction::vsync, pin_::portID, pin_::pinID>::value;
    GPIOPin<pin_::portID, pin_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, value);

    if constexpr (polarity_ == PinPolarity::activeHigh)
        Bits::set(_ltdc->GCR, LTDC_GCR_VSPOL);
    else if constexpr (polarity_ == PinPolarity::activeLow)
        Bits::clear(_ltdc->GCR, LTDC_GCR_VSPOL);
}


/// ---------------------------------------------------------------------------
/// @brief    Configura el pin PC
/// @tparam   pin_: El pin.
/// @tparam   polarity_: La polaritat.
///
template <typename pin_, LTDCDevice::PinPolarity polarity_>
void LTDCDevice::initPinPC() {

    auto value = PinTraits<internal::PinFunction::pc, pin_::portID, pin_::pinID>::value;
    GPIOPin<pin_::portID, pin_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, value);

    if constexpr (polarity_ == PinPolarity::activeHigh)
        Bits::set(_ltdc->GCR, LTDC_GCR_PCPOL);
    else if constexpr (polarity_ == PinPolarity::activeLow)
        Bits::clear(_ltdc->GCR, LTDC_GCR_PCPOL);
}


/// ---------------------------------------------------------------------------
/// @brief    Configura el pin DE
/// @tparam   pin_: El pin.
/// @tparam   polarity_: La polaritat.
///
template <typename pin_, LTDCDevice::PinPolarity polarity_>
void LTDCDevice::initPinDE() {

    auto value = PinTraits<internal::PinFunction::de, pin_::portID, pin_::pinID>::value;
    GPIOPin<pin_::portID, pin_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, value);

    if constexpr (polarity_ == PinPolarity::activeHigh)
        Bits::set(_ltdc->GCR, LTDC_GCR_DEPOL);
    else if constexpr (polarity_ == PinPolarity::activeLow)
        Bits::clear(_ltdc->GCR, LTDC_GCR_DEPOL);
}


template <typename pinR2_, typename pinR3_, typename pinR4_, typename pinR5_, typename pinR6_, typename pinR7_>
void LTDCDevice::initPinRX() {

    GPIOPin<pinR2_::portID, pinR2_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::r2, pinR2_::portID, pinR2_::pinID>::value);
    GPIOPin<pinR3_::portID, pinR3_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::r3, pinR3_::portID, pinR3_::pinID>::value);
    GPIOPin<pinR4_::portID, pinR4_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::r4, pinR4_::portID, pinR4_::pinID>::value);
    GPIOPin<pinR5_::portID, pinR5_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::r5, pinR5_::portID, pinR5_::pinID>::value);
    GPIOPin<pinR6_::portID, pinR6_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::r6, pinR6_::portID, pinR6_::pinID>::value);
    GPIOPin<pinR7_::portID, pinR7_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::r7, pinR7_::portID, pinR7_::pinID>::value);
}


template <typename pinR0_, typename pinR1_, typename pinR2_, typename pinR3_, typename pinR4_, typename pinR5_, typename pinR6_, typename pinR7_>
void LTDCDevice::initPinRX() {

    GPIOPin<pinR0_::portID, pinR0_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::r0, pinR0_::portID, pinR0_::pinID>::value);
    GPIOPin<pinR1_::portID, pinR1_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::r1, pinR1_::portID, pinR1_::pinID>::value);
    GPIOPin<pinR2_::portID, pinR2_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::r2, pinR2_::portID, pinR2_::pinID>::value);
    GPIOPin<pinR3_::portID, pinR3_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::r3, pinR3_::portID, pinR3_::pinID>::value);
    GPIOPin<pinR4_::portID, pinR4_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::r4, pinR4_::portID, pinR4_::pinID>::value);
    GPIOPin<pinR5_::portID, pinR5_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::r5, pinR5_::portID, pinR5_::pinID>::value);
    GPIOPin<pinR6_::portID, pinR6_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::r6, pinR6_::portID, pinR6_::pinID>::value);
    GPIOPin<pinR7_::portID, pinR7_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::r7, pinR7_::portID, pinR7_::pinID>::value);
}


template <typename pinG2_, typename pinG3_, typename pinG4_, typename pinG5_, typename pinG6_, typename pinG7_>
void LTDCDevice::initPinGX() {

    GPIOPin<pinG2_::portID, pinG2_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::g2, pinG2_::portID, pinG2_::pinID>::value);
    GPIOPin<pinG3_::portID, pinG3_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::g3, pinG3_::portID, pinG3_::pinID>::value);
    GPIOPin<pinG4_::portID, pinG4_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::g4, pinG4_::portID, pinG4_::pinID>::value);
    GPIOPin<pinG5_::portID, pinG5_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::g5, pinG5_::portID, pinG5_::pinID>::value);
    GPIOPin<pinG6_::portID, pinG6_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::g6, pinG6_::portID, pinG6_::pinID>::value);
    GPIOPin<pinG7_::portID, pinG7_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::g7, pinG7_::portID, pinG7_::pinID>::value);
}


template <typename pinG0_, typename pinG1_, typename pinG2_, typename pinG3_, typename pinG4_, typename pinG5_, typename pinG6_, typename pinG7_>
void LTDCDevice::initPinGX() {

    GPIOPin<pinG0_::portID, pinG0_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::g0, pinG0_::portID, pinG0_::pinID>::value);
    GPIOPin<pinG1_::portID, pinG1_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::g1, pinG1_::portID, pinG1_::pinID>::value);
    GPIOPin<pinG2_::portID, pinG2_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::g2, pinG2_::portID, pinG2_::pinID>::value);
    GPIOPin<pinG3_::portID, pinG3_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::g3, pinG3_::portID, pinG3_::pinID>::value);
    GPIOPin<pinG4_::portID, pinG4_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::g4, pinG4_::portID, pinG4_::pinID>::value);
    GPIOPin<pinG5_::portID, pinG5_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::g5, pinG5_::portID, pinG5_::pinID>::value);
    GPIOPin<pinG6_::portID, pinG6_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::g6, pinG6_::portID, pinG6_::pinID>::value);
    GPIOPin<pinG7_::portID, pinG7_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::g7, pinG7_::portID, pinG7_::pinID>::value);
}


template <typename pinB2_, typename pinB3_, typename pinB4_, typename pinB5_, typename pinB6_, typename pinB7_>
void LTDCDevice::initPinBX() {

    GPIOPin<pinB2_::portID, pinB2_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::b2, pinB2_::portID, pinB2_::pinID>::value);
    GPIOPin<pinB3_::portID, pinB3_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::b3, pinB3_::portID, pinB3_::pinID>::value);
    GPIOPin<pinB4_::portID, pinB4_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::b4, pinB4_::portID, pinB4_::pinID>::value);
    GPIOPin<pinB5_::portID, pinB5_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::b5, pinB5_::portID, pinB5_::pinID>::value);
    GPIOPin<pinB6_::portID, pinB6_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::b6, pinB6_::portID, pinB6_::pinID>::value);
    GPIOPin<pinB7_::portID, pinB7_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::b7, pinB7_::portID, pinB7_::pinID>::value);
}


template <typename pinB0_, typename pinB1_, typename pinB2_, typename pinB3_, typename pinB4_, typename pinB5_, typename pinB6_, typename pinB7_>
void LTDCDevice::initPinBX() {

    GPIOPin<pinB0_::portID, pinB0_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::b0, pinB0_::portID, pinB0_::pinID>::value);
    GPIOPin<pinB1_::portID, pinB1_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::b1, pinB1_::portID, pinB1_::pinID>::value);
    GPIOPin<pinB2_::portID, pinB2_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::b2, pinB2_::portID, pinB2_::pinID>::value);
    GPIOPin<pinB3_::portID, pinB3_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::b3, pinB3_::portID, pinB3_::pinID>::value);
    GPIOPin<pinB4_::portID, pinB4_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::b4, pinB4_::portID, pinB4_::pinID>::value);
    GPIOPin<pinB5_::portID, pinB5_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::b5, pinB5_::portID, pinB5_::pinID>::value);
    GPIOPin<pinB6_::portID, pinB6_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::b6, pinB6_::portID, pinB6_::pinID>::value);
    GPIOPin<pinB7_::portID, pinB7_::pinID>::initAlternate(OutputType::pushPull, PullUpDown::none, Speed::fast, PinTraits<internal::PinFunction::b7, pinB7_::portID, pinB7_::pinID>::value);
}
