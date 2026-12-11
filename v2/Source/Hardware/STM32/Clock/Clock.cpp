module Eos.Hardware.Clock;


using namespace eos;
using namespace eos::hardware::clock;


extern "C" {
	extern UInt32 SystemCoreClock;
}


/// ---------------------------------------------------------------------------
/// @brief    Actualitza la variable global SystemCoreClock.
///
void Clock::updateSystemCoreClock() {

	SystemCoreClock = getClockFrequency(ClockID::hclk);
}
