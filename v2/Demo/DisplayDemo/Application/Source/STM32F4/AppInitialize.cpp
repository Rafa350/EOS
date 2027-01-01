#include "eos.h"
#include "eosAssert.h"
#include "Hardware/Hardware.h"
#include "stm32f4xx_hal.h"
#include "stm32f429i_discovery.h"
#include "stm32f429i_discovery_sdram.h"


import App.Application;
import Eos.Hardware.Clock;
import Eos.Hardware.Flash;


using namespace eos;
using namespace eos::hardware::clock;
using namespace eos::hardware::flash;


/// ----------------------------------------------------------------------
/// \brief Inicialitza el rellotge del sistema.
///
static void initializeClk() {

	// Enable Power Control clock
	//
	__HAL_RCC_PWR_CLK_ENABLE();

	// The voltage scaling allows optimizing the power consumption when the device is
	// clocked below the maximum system frequency, to update the voltage scaling value
	// regarding system frequency refer to product datasheet.
	//
	__HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

#if 0

	// Enable HSE Oscillator and activate PLL with HSE as source
	//
	RCC_OscInitTypeDef oscInit;
	oscInit.OscillatorType = RCC_OSCILLATORTYPE_HSE;
	oscInit.HSEState = RCC_HSE_ON;
	oscInit.PLL.PLLState = RCC_PLL_ON;
	oscInit.PLL.PLLSource = RCC_PLLSOURCE_HSE;
	oscInit.PLL.PLLM = 8;
	oscInit.PLL.PLLN = 360;
	oscInit.PLL.PLLP = RCC_PLLP_DIV2;
	oscInit.PLL.PLLQ = 7;
	HAL_RCC_OscConfig(&oscInit);

	// Activate the Over-Drive mode
	//
	HAL_PWREx_EnableOverDrive();

	// Select PLL as system clock source and configure the HCLK, PCLK1 and PCLK2
	// clocks dividers
	//
	RCC_ClkInitTypeDef clkInit;
	clkInit.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
	clkInit.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
	clkInit.AHBCLKDivider = RCC_SYSCLK_DIV1;
	clkInit.APB1CLKDivider = RCC_HCLK_DIV4;
	clkInit.APB2CLKDivider = RCC_HCLK_DIV2;
	HAL_RCC_ClockConfig(&clkInit, FLASH_LATENCY_5);

#else
	// Habilita el rellotje extern.
	//
	Clock::enableHSE();

	// Configura el PLL
	// HSE=8MHz, M=8, N=360
	// VCO = HSE / M = 1MHz
	// PLL-P = (VCO * N) / P = 180MHz
	// PLL-Q = (VCO * N) / Q =
	// PLL-R = (VCO * N) / R = 180MHz
	//
	Clock::disablePLL();
	Clock::configureVCO(Clock::PLLsource::hse, 8);
	Clock::configurePLL(360, Clock::PLLPdivider::div2, Clock::PLLQdivider::div7, Clock::PLLRdivider::div2);
	Clock::enablePLL();

	// Configura el PLLSAI
	// N=192, R=4, portR=8
	// PLLSAI-R = (VCO * N) / R / postR = 24MHz
	//
#if 1
	Clock::disablePLLSAI();
	Clock::configurePLLSAI(
		192,
		Clock::PLLSAIPdivider::div4, // No importa
		Clock::PLLSAIQdivider::div4, // No importa
		Clock::PLLSAIRdivider::div4
	);
	Clock::configurePLLSAIPostDividers(
		Clock::PLLSAIQPostDivider::div2, // No importa
		Clock::PLLSAIRPostDivider::div8);
	Clock::enablePLLSAI();
#endif
	// Selecciona el PLL com a rellotje del sistema
	//
	Clock::selectSystemClock(
		Clock::SystemClockSource::pll,
		Flash::Latency::fl5
	);

	// Configura els divisors del clock dels bus
	//
	Clock::setAHBPrescaler(Clock::AHBPrescaler::div1);
	Clock::setAPB1Prescaler(Clock::APBPrescaler::div4);
	Clock::setAPB2Prescaler(Clock::APBPrescaler::div2);
#endif

	// Inicialitza rellotge del modul LTDC
	// -Configure PLLSAI prescalers for LCD
	// -Enable Pixel Clock
	// -PLLSAI_VCO Input = HSE_VALUE/PLL_M = 1 Mhz
	// -PLLSAI_VCO Output = PLLSAI_VCO Input * PLLSAI_N = 192 Mhz
	// -PLLLCDCLK = PLLSAI_VCO Output/PLLSAI_R = 192/4 = 96 Mhz
	// -LTDC clock frequency = PLLLCDCLK / RCC_PLLSAIDivR = 96/4 = 24 Mhz
	//
#if 0
    RCC_PeriphCLKInitTypeDef pclkInit;
    pclkInit.PeriphClockSelection = RCC_PERIPHCLK_LTDC;
    pclkInit.PLLSAI.PLLSAIN = 192;
    pclkInit.PLLSAI.PLLSAIR = 4;
    pclkInit.PLLSAIDivR = RCC_PLLSAIDIVR_8;
    HAL_RCCEx_PeriphCLKConfig(&pclkInit);
#endif

	Clock::updateSystemCoreClock();

	// Activate the Over-Drive mode
	//
	HAL_PWREx_EnableOverDrive();
}


/// ----------------------------------------------------------------------
/// \brief Inicialitza la SDRAM
///
static void initializeSDRAM() {

	BSP_SDRAM_Init();
	BSP_SDRAM_Initialization_sequence(REFRESH_COUNT);
}


/// ----------------------------------------------------------------------
/// \brief Inicialitza el hardware del sistema.
///
void appInitialize() {

	HAL_Init();

	initializeClk();
	initializeSDRAM();

#ifdef EOS_DEBUG
	__HAL_FREEZE_TIM6_DBGMCU();
#endif
}
