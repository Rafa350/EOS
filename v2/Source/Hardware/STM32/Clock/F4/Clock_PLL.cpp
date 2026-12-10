module;

#include "hardware.h"


module Eos.Hardware.Clock;

import Eos.Bits;


using namespace eos;
using namespace eos::hardware::clock;


static_assert(platformCheck("STM32F4xxxx"));
