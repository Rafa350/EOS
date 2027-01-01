export module Eos.Hardware.Clock;

import Eos.Bits;
import Eos.Hardware.Flash;
import Eos.Platform;
import Eos.Types;


namespace eos::hardware::clock {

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
    using SystemClockSource_F4xx = SystemClockSource_Type2;
    using SystemClockSource_F7xx = SystemClockSource_Type2;
    using SystemClockSource_G0xx = SystemClockSource_Type1;


    // Origen del PLL
    //
    enum class PLLSource_Type1 { hsi16, hse };
    enum class PLLSource_Type2 { hsi, hse };
    using PLLSource_F4xx = PLLSource_Type2;
    using PLLSource_F7xx = PLLSource_Type2;
    using PLLSource_G0xx = PLLSource_Type1;


    // Divisor de la sortida PLL-P (Els valors del enumerador estan ajustats a cada CPU)
    //
    enum class PLLPdivider_Type1 {
        disabled, div2, div3, div4, div5, div6, div7, div8, div9,
        div10, div11, div12, div13, div14, div15, div16, div17, div18, div19,
        div20, div21, div22, div23, div24, div25, div26, div27, div28, div29,
        div30, div31, div32
    };
    enum class PLLPdivider_Type2 {
        div2, div4, div6, div8
    };
    using PLLPdivider_F4xx = PLLPdivider_Type2;
    using PLLPdivider_G0xx = PLLPdivider_Type1;


    // Divisor de la sortida PLL-Q (Els valors del enumerador estan ajustats a cada CPU)
    //
    enum class PLLQdivider_Type1 {
        disabled, div2, div3, div4, div5, div6, div7, div8
    };
    enum class PLLQdivider_Type2 {
        div2 = 2, div3, div4, div5, div6, div7, div8, div9, div10, div11,
        div12, div13, div14, div15
    };
    using PLLQdivider_F4xx = PLLQdivider_Type2;
    using PLLQdivider_G0xx = PLLQdivider_Type1;


    // Divisor de la sortida PLL-R (Els valors del enumerador estan ajustats a cada CPU)
    //
    enum class PLLRdivider_Type1 {
        disabled, div2, div3, div4, div5, div6, div7, div8,
    };
    enum class PLLRdivider_Type2 {
        div2 = 2, div3, div4, div5, div6, div7
    };
    using PLLRdivider_F4xx = PLLRdivider_Type2;
    using PLLRdivider_G0xx = PLLRdivider_Type1;

    // Divisor ded la sortida PLLSAI-P
    //
    enum class PLLSAIPdivider {
        div2, div4, div6, div8
    };
    using PLLSAIPdivider_F4xx = PLLSAIPdivider;

    // Divisor ded la sortida PLLSAI-Q
    //
    enum class PLLSAIQdivider {
        div2 = 2, div3, div4, div5, div6, div7, div8, div9, div10, div11, div12, div13, div14, div15
    };
    using PLLSAIQdivider_F4xx = PLLSAIQdivider;

    enum class PLLSAIQPostDivider {
        div1, div2, div3, div4, div5, div6, div7, div8, div9,
        div10, div11, div12, div13, div14, div15, div16, div17, div18, div19,
        div20, div21, div22, div23, div24, div25, div26, div27, div28, div29,
        div30, div31, div32
    };
    using PLLSAIQPostDivider_F4xx = PLLSAIQPostDivider;

    // Divisor de la sortida PLLSAI-R
    //
    enum class PLLSAIRdivider {
        div2 = 2, div3, div4, div5, div6, div7
    };
    using PLLSAIRdivider_F4xx = PLLSAIRdivider;

    enum class PLLSAIRPostDivider {
        div2, div4, div8, div16
    };
    using PLLSAIRPostDivider_F4xx = PLLSAIRPostDivider;


    // Prescalers AHB
    //
    enum class AHBPrescaler {
        div1   = 0b0000,
        div2   = 0b1000,
        div4   = 0b1001,
        div8   = 0b1010,
        div16  = 0b1011,
        div64  = 0b1100,
        div128 = 0b1101,
        div256 = 0b1110,
        div512 = 0b1111
    };
    using AHBPrescaler_F4xx = AHBPrescaler;
    using AHBPrescaler_G0xx = AHBPrescaler;


    // Prescalers APB
    //
    enum class APBPrescaler {
        div1  = 0b000,
        div2  = 0b100,
        div4  = 0b101,
        div8  = 0b110,
        div16 = 0b111
    };
    using APBPrescaler_F4xx = APBPrescaler;
    using APBPrescaler_G0xx = APBPrescaler;


    // Seleccio del tipus del osciladors HSI a implementar
    //
    enum class HSI_Type {none, g0, f4};
    enum class HSI16_Type {none, standard};
    enum class HSI48_Type {none, standard};


    // Seleccio del tipus de PLL a implementat
    //
    enum class PLL_Type {g0, f4, f7};


    // Seleccio del tipus de prescalers
    //
    enum class Prescaler_Type {g0, f4, f7};


    // Traits depenents de la plataforma
    //
    template <PlatformID platformId_>
    class ClockTraitsX;

    template <>
    class ClockTraitsX<PlatformID::STM32_F429_ZI> {
        public:
            static constexpr HSI_Type hsi             = HSI_Type::f4;
            static constexpr HSI16_Type hsi16         = HSI16_Type::none;
            static constexpr HSI48_Type hsi48         = HSI48_Type::none;
            static constexpr PLL_Type pll             = PLL_Type::f4;
            static constexpr Prescaler_Type prescaler = Prescaler_Type::f4;

        public:
            using ClockID = ClockID_F4xx;
            using SystemClockSource = SystemClockSource_F4xx;
    };

    template <>
    class ClockTraitsX<PlatformID::STM32_G0B1_RE> {
        public:
            static constexpr HSI_Type hsi             = HSI_Type::none;
            static constexpr HSI16_Type hsi16         = HSI16_Type::standard;
            static constexpr HSI48_Type hsi48         = HSI48_Type::standard;
            static constexpr PLL_Type pll             = PLL_Type::g0;
            static constexpr Prescaler_Type prescaler = Prescaler_Type::g0;

        public:
            using ClockID = ClockID_G0Bx;
            using SystemClockSource = SystemClockSource_G0xx;
    };

    using ClockTraits = ClockTraitsX<Platform::id>;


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
            using PLLsource   = PLLSource_F4xx;
            using PLLPdivider = PLLPdivider_F4xx;
            using PLLQdivider = PLLQdivider_F4xx;
            using PLLRdivider = PLLRdivider_F4xx;
            using PLLSAIPdivider = PLLSAIPdivider_F4xx;
            using PLLSAIQdivider = PLLSAIQdivider_F4xx;
            using PLLSAIRdivider = PLLSAIRdivider_F4xx;
            using PLLSAIQPostDivider = PLLSAIQPostDivider_F4xx;
            using PLLSAIRPostDivider = PLLSAIRPostDivider_F4xx;

        public:
            static void enablePLL();
            static void disablePLL();
            [[nodiscard]] static bool isPLLEnabled();

            static void enablePLLSAI();
            static void disablePLLSAI();
            [[nodiscard]] static bool isPLLSAIEnabled();

            static bool configureVCO(PLLsource source, UInt32 vcoDivider);
            static bool configurePLL(UInt32 multiplier, PLLPdivider divP, PLLQdivider divQ, PLLRdivider divR);
            static bool configurePLLSAI(UInt32 multiplier, PLLSAIPdivider divP, PLLSAIQdivider divQ, PLLSAIRdivider divR);
            static bool configurePLLSAIPostDividers(PLLSAIQPostDivider divQ, PLLSAIRPostDivider divR);
    };

    template<>
    class Clock_PLL<PLL_Type::g0>: private StaticClass<Clock_PLL<PLL_Type::g0>> {
        public:
            using PLLsource   = PLLSource_G0xx;
            using PLLPdivider = PLLPdivider_G0xx;
            using PLLQdivider = PLLQdivider_G0xx;
            using PLLRdivider = PLLRdivider_G0xx;

        public:
            static void enablePLL();
            static void disablePLL();
            [[nodiscard]] static bool isPLLEnabled();

            static bool configurePLL(PLLsource source, UInt32 multiplier, UInt32 divider,
                    PLLPdivider divP, PLLQdivider divQ, PLLRdivider divR);
    };

    // ------------------------------------------
    // Interficie pels divisors del bus AHB i APB
    //
    template <Prescaler_Type prescaler_>
    class Clock_Prescaler: private StaticClass<Clock_Prescaler<prescaler_>> {
        // Buida per defecte.
    };

    template <>
    class Clock_Prescaler<Prescaler_Type::f4>: private StaticClass<Clock_Prescaler<Prescaler_Type::f4>> {
        public:
            using AHBPrescaler = AHBPrescaler_F4xx;
            using APBPrescaler = APBPrescaler_F4xx;

        public:
            static void setAHBPrescaler(AHBPrescaler prescaler);
            static void setAPB1Prescaler(APBPrescaler prescaler);
            static void setAPB2Prescaler(APBPrescaler prescaler);
    };

    template <>
    class Clock_Prescaler<Prescaler_Type::g0>: private StaticClass<Clock_Prescaler<Prescaler_Type::g0>> {
        public:
            using AHBPrescaler = AHBPrescaler_G0xx;
            using APBPrescaler = APBPrescaler_G0xx;

        public:
            static void setAHBPrescaler(AHBPrescaler prescaler);
            static void setAPBPrescaler(APBPrescaler prescaler);
    };
}


export namespace eos::hardware::clock {

    class Clock:
        private StaticClass<Clock>,
        public Clock_HSI<ClockTraits::hsi>,
        public Clock_HSI16<ClockTraits::hsi16>,
        public Clock_HSI48<ClockTraits::hsi48>,
        public Clock_PLL<ClockTraits::pll>,
        public Clock_Prescaler<ClockTraits::prescaler> {

        public:
            using ClockID = ClockTraits::ClockID;
            using SystemClockSource = ClockTraits::SystemClockSource;
            using FlashLatency = flash::Flash::Latency;

            enum class HSEBypass {
                disabled,
                enabled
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

            [[nodiscard]] static UInt32 getClockFrequency(ClockID clockID);

            static void updateSystemCoreClock();
    };
}
