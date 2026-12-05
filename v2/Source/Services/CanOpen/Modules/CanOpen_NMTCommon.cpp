export module Eos.Services.CanOpen.NMTCommon;

import Eos.Services.CanOpen._Types;
import Eos.Types;


export namespace eos {

	enum class NmtCS: UInt8 {
		start               = 1,
		stop                = 2,
		enterPreOperational = 128,
		resetNode           = 129,
		resetCommunication  = 130
	};

    struct __attribute__((packed)) NmtFrame {
		union {
			UInt8 raw[2];
			struct {
				NmtCS cs;
				NodeID nodeId;
			} content;
		};
	};

	static_assert(sizeof(NmtFrame) == 2, "La trama NMT ha de tenir un tamany de 2 bytes.");

}
