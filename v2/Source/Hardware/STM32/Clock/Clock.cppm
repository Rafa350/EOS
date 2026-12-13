export module Eos.Hardware.Clock;

import Eos.Bits;
import Eos.Hardware.Flash;
import Eos.Platform;
import Eos.Types;


namespace eos::hardware::clock::internal {

    // Identificador del Clock
    //
    enum class ClockID_Type1 { sysclk, pclk, timpclk, hclk, hclk8, hse,
                                hsi16, lse, lsi, hsisys, pllpclk, pllqclk,
                                pllrclk };
    enum class ClockID_Type2 { sysclk, pclk, timpclk, hclk, hclk8, hse,
                                hsi16, hsi48, lse, lsi, hsisys, pllpclk,
                                pllqclk, pllrclk };
    enum class ClockID_Type3 { sysclk, pclk1, pclk2, tim1clk, tim2clk,
                                hclk, hse, hsi, lse, lsi };
    using ClockID_G0xx = ClockID_Type1;
    using ClockID_G0Bx = ClockID_Type2;
    using ClockID_F4xx = ClockID_Type3;
    using ClockID_F7xx = ClockID_Type3;


    // Origen del clock del sistema
    //
    enum class SystemClockSource_Type1 { lsi, lse, hse, pllrclk, hsisys };
    enum class SystemClockSource_Type2 { hsi, hse, pll };
    using SystemClockSource_G0xx = SystemClockSource_Type1;
    using SystemClockSource_F4xx = SystemClockSource_Type2;
    using SystemClockSource_F7xx = SystemClockSource_Type2;


    // Origen del PLL
    //
    enum class PLLSource_Type1 { hsi16, hse };
    enum class PLLSource_Type2 { hsi, hse };
    using PLLSource_G0xx = PLLSource_Type1;
    using PLLSource_F4xx = PLLSource_Type2;
    using PLLSource_F7xx = PLLSource_Type2;


    // Tipos del osciladors HSI
    //
    enum class HSI_Type {none, g0, f4};
    enum class HSI16_Type {none, standard};
    enum class HSI48_Type {none, standard};

    // Tipus de PLL
    //
    enum class PLL_Type {g0, f4, f7};

    // Divisor del PLL-P
    //
    enum class PLLPdivider_Type1 {
        div2, div3, div4, div5, div6, div7, div8, div9,
        div10, div11, div12, div13, div14, div15, div16, div17, div18, div19,
        div20, div21, div22, div23, div24, div25, div26, div27, div28, div29,
        div30, div31, div32,
        disabled,
        div1 = disabled
    };
    using PLLPdivider_G0xx = PLLPdivider_Type1;
    using PLLPdivider_F4xx = PLLPdivider_Type1;

    // Divisor del PLL-Q
    //
    enum class PLLQdivider_Type1 {
        div2, div3, div4, div5, div6, div7, div8,
        disabled,
        div1 = disabled
    };
    using PLLQdivider_G0xx = PLLQdivider_Type1;
    using PLLQdivider_F4xx = PLLQdivider_Type1;

    // Divisor del PLL-R
    //
    enum class PLLRdivider_Type1 {
        div2, div3, div4, div5, div6, div7, div8,
        disabled,
        div1 = disabled
    };
    using PLLRdivider_G0xx = PLLRdivider_Type1;
    using PLLRdivider_F4xx = PLLRdivider_Type1;


    // Traits depenents de la plataforma
    //
    template <PlatformID platformId_>
    class PlatformTraitsX;

    template <>
    class PlatformTraitsX<PlatformID::STM32_F429_ZI> {
        public:
            static constexpr HSI_Type hsi     = HSI_Type::f4;
            static constexpr HSI16_Type hsi16 = HSI16_Type::none;
            static constexpr HSI48_Type hsi48 = HSI48_Type::none;
            static constexpr PLL_Type pll     = PLL_Type::f4;

        public:
            using ClockID           = ClockID_F4xx;
            using SystemClockSource = SystemClockSource_F4xx;
            using PLLSource         = PLLSource_F4xx;
            using PLLPdivider       = PLLPdivider_F4xx;
            using PLLQdivider       = PLLQdivider_F4xx;
            using PLLRdivider       = PLLRdivider_F4xx;
    };

    template <>
    class PlatformTraitsX<PlatformID::STM32_G0B1_RE> {
        public:
            static constexpr HSI_Type hsi     = HSI_Type::none;
            static constexpr HSI16_Type hsi16 = HSI16_Type::standard;
            static constexpr HSI48_Type hsi48 = HSI48_Type::standard;
            static constexpr PLL_Type pll     = PLL_Type::g0;

        public:
            using ClockID           = ClockID_G0Bx;
            using SystemClockSource = SystemClockSource_G0xx;
            using PLLSource         = PLLSource_G0xx;
            using PLLPdivider       = PLLPdivider_G0xx;
            using PLLQdivider       = PLLQdivider_G0xx;
            using PLLRdivider       = PLLRdivider_G0xx;
    };

    using PlatformTraits = PlatformTraitsX<Platform::id>;


    // ------------------
    // Interficie per HSI
    //
    template <HSI_Type hsi_>
    class Clock_HSI: private StaticClass<Clock_HSI<hsi_>> {
        // Buida per defecte
    };

    template <>
    class Clock_HSI<HSI_Type::f4>: private StaticClass<Clock_HSI<HSI_Type::f4>> {
        public:
            static void enableHSI();
            static void disableHSI();
            [[nodiscard]] static bool isHSIEnabled();
    };


    // --------------------
    // Interficie per HSI16
    //
    template <HSI16_Type hsi16_>
    class Clock_HSI16: private StaticClass<Clock_HSI16<hsi16_>> {
        // Buida per defecte
    };

    template <>
    class Clock_HSI16<HSI16_Type::standard>: private StaticClass<Clock_HSI16<HSI16_Type::standard>> {
        public:
            static void enableHSI16(bool kernelMode = false);
            static void disableHSI16();
            [[nodiscard]] static bool isHSI16Enabled();
    };


    // --------------------
    // Interficie per HSI48
    //
    template <HSI48_Type hsi48_>
    class Clock_HSI48: private StaticClass<Clock_HSI48<hsi48_>> {
        // Buida per defecte
    };

    template <>
    class Clock_HSI48<HSI48_Type::standard>: private StaticClass<Clock_HSI48<HSI48_Type::standard>> {
        public:
            static void enableHSI48();
            static void disableHSI48();
            [[nodiscard]] static bool isHSI48Enabled();
    };


    // ------------------
    // Interficie per PLL
    //
    template <PLL_Type pll_>
    class Clock_PLL: private StaticClass<Clock_PLL<pll_>> {
        // Buida per defecte.
    };

    template<>
    class Clock_PLL<PLL_Type::f4>: private StaticClass<Clock_PLL<PLL_Type::f4>> {
        public:
            using PLLsource   = PlatformTraits::PLLSource;
            using PLLPdivider = PlatformTraits::PLLPdivider;
            using PLLQdivider = PlatformTraits::PLLQdivider;
            using PLLRdivider = PlatformTraits::PLLRdivider;

        public:
            static void enablePLL();
            static void disablePLL();
            [[nodiscard]] static bool isPLLEnabled();

            static void enablePLLSAI();
            static void disablePLLSAI();
            [[nodiscard]] static bool isPLLSAIEnabled();

            static bool configurePLL(PLLsource source, UInt32 multiplier, UInt32 divider,
                PLLPdivider divP, PLLQdivider divQ);

            static bool configurePLLSAI(UInt32 multiplier, PLLQdivider divQ, PLLRdivider divR);
    };

    template<>
    class Clock_PLL<PLL_Type::g0>: private StaticClass<Clock_PLL<PLL_Type::g0>> {
        public:
            using PLLsource   = PlatformTraits::PLLSource;
            using PLLPdivider = PlatformTraits::PLLPdivider;
            using PLLQdivider = PlatformTraits::PLLQdivider;
            using PLLRdivider = PlatformTraits::PLLRdivider;

        public:
            static void enablePLL();
            static void disablePLL();
            [[nodiscard]] static bool isPLLEnabled();

            static bool configurePLL(PLLsource source, UInt32 multiplier, UInt32 divider,
                    PLLPdivider divP, PLLQdivider divQ, PLLRdivider divR);
    };
}


export namespace eos::hardware::clock {

    class Clock:
        private StaticClass<Clock>,
        public internal::Clock_HSI<internal::PlatformTraits::hsi>,
        public internal::Clock_HSI16<internal::PlatformTraits::hsi16>,
        public internal::Clock_HSI48<internal::PlatformTraits::hsi48>,
        public internal::Clock_PLL<internal::PlatformTraits::pll> {

        public:
            using ClockID = internal::PlatformTraits::ClockID;
            using SystemClockSource = internal::PlatformTraits::SystemClockSource;
            using FlashLatency = flash::Flash::Latency;

            enum class HSEBypass {
                disabled,
                enabled
            };

            enum class AHBPrescaler {
                div1, div2, div4, div8, div16, div64, div128, div256, div512
            };

            enum class APBPrescaler {
                div1, div2, div4, div8, div16
            };

        public:

            // Control del oscilador LSE
            //
            static void enableLSE();
            static void disableLSE();
            [[nodiscard]] static bool isLSEEnabled();

            // Control del oscilador HSE
            //
            static void enableHSE(HSEBypass bypass = HSEBypass::disabled);
            static void disableHSE();
            [[nodiscard]] static bool isHSEEnabled();

            // Control del oscilador LSI
            //
            static void enableLSI();
            static void disableLSI();
            [[nodiscard]] static bool isLSIEnabled();

            // Configuracio dels rellotges del sistema
            //
            static bool selectSystemClock(SystemClockSource source, FlashLatency fl);
            static void setAHBPrescaler(AHBPrescaler prescaler);
            static void setAPBPrescaler(APBPrescaler prescaler);

            [[nodiscard]] static UInt32 getClockFrequency(ClockID clockID);

            static void updateSystemCoreClock();
    };
}
