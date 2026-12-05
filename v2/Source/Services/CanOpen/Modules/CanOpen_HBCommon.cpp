export module Eos.Services.CanOpen.HBCommon;

import Eos.Types;


export namespace eos {

    enum class HbState : UInt8 {
        bootup         = 0,
        stop           = 4,
        operational    = 5,
        preOperational = 127
    };

    struct __attribute__((packed)) HbFrame {
        union {
            UInt8 raw[1];
            struct {
                HbState state : 7; // Estat
                UInt8   r     : 1; // Reservat
            } content;
        };
    };

    static_assert(sizeof(HbFrame) == 1, "La trama HB ha de tenir un tamany de 1 byte.");
}
