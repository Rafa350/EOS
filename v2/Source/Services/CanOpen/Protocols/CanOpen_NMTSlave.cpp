export module Eos.Services.CanOpen.NMTSlave;

import Eos.Events;
import Eos.Services.CanOpen._Types;
import Eos.Services.CanOpen.NMTCommon;
import Eos.Types;


export namespace eos {

    class NMTSlave final: private NonCopyableClass {
        public:
            struct CommandEventArgs {
                NodeID nodeId;
                NmtCommand command;
            };
            using CommandEventRaiser = EventRaiser<NMTSlave, CommandEventArgs>;
			using ICommandEvent = CommandEventRaiser::IEvent;
			template <typename Instance_> using CommandEvent = CommandEventRaiser::Event<Instance_>;

        private:
            CommandEventRaiser _commandEventRaiser;

        private:
            void command(NmtCommand command, NodeID nodeId);

        public:
            NMTSlave();

            void enableCommandEvent(ICommandEvent &event) {
				_commandEventRaiser.enable(event);
			}

            void processMasterRequest(const NmtFrame *frame);
    };
}


using namespace eos;


/// ---------------------------------------------------------------------------
/// @brief    Constructor.
///
NMTSlave::NMTSlave() {

}


void NMTSlave::processMasterRequest(
    const NmtFrame *frame) {

    command(frame->command, frame->nodeId);
}


void NMTSlave::command(
    NmtCommand command,
    NodeID nodeId) {

    if (_commandEventRaiser) {
        CommandEventArgs args = {
            .nodeId {nodeId},
            .command {command}
        };
        _commandEventRaiser(this, &args);
    }
}
