export module Eos.Services.CanOpen.NMTCommon;

import Eos.Services.CanOpen._Types;
import Eos.Types;


export namespace eos {

	enum class NmtCommand: UInt8 {
		start               = 0x01,
		stop                = 0x02,
		enterPreOperational = 0x80,
		resetNode           = 0x81,
		resetCommunication  = 0x82
	};

    struct __attribute__((packed)) NmtFrame {
		NmtCommand command;
		NodeID nodeId;
	};

}
