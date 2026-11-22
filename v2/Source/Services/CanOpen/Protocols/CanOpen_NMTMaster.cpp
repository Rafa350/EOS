export module Eos.Services.CanOpen.NMTMaster;

import Eos.Events;
import Eos.Services.CanOpen._Types;
import Eos.Services.CanOpen.NMTCommon;
import Eos.Types;


export namespace eos {

    class NMTMaster final: private NonCopyableClass {
        public:
            struct TransmitFrameEventArgs {
                CobID cobId;
                const UInt8 *frame;
                UInt32 frameSize;
            };
    		using TransmitFrameEventRaiser = EventRaiser<NMTMaster, TransmitFrameEventArgs>;
			using ITransmitFrameEvent = TransmitFrameEventRaiser::IEvent;
			template <typename Instance_> using TransmitFrameEvent = TransmitFrameEventRaiser::Event<Instance_>;

        private:
            TransmitFrameEventRaiser _transmitFrameEventRaiser;

        private:
            void transmitFrame(CobID cobId, const NmtFrame *frame);

        public:
            NMTMaster();

			void enableTransmitFrameEvent(ITransmitFrameEvent &event) {
				_transmitFrameEventRaiser.enable(event);
			}

			void start(NodeID remoteId);
			void stop(NodeID remoteId);
			void enterPreOperational(NodeID remoteId);
			void resetNode(NodeID remoteId);
			void resetCommunication(NodeID remoteId);
    };
}


using namespace eos;


/// ---------------------------------------------------------------------------
/// @brief    Contructor.
/// @param    event: L'event 'TransmitFrame'.
///
NMTMaster::NMTMaster() {
}


/// ---------------------------------------------------------------------------
/// @brief    Posa un node en estat 'operational'.
/// @param    remoteId: Node remot.
///
void NMTMaster::start(
	NodeID remoteId) {

	// Emet la comanda NMT 'Start'
	//
	NmtFrame frame = {
		.command {NmtCommand::start},
		.nodeId {remoteId}
	};

    transmitFrame(CobID::makeNMT(), &frame);
}


/// ---------------------------------------------------------------------------
/// @brief    Posar un node en estat 'stoped'
/// @param    remoteId: Node destinatati
///
void NMTMaster::stop(
	NodeID remoteId) {

	// Emet la comanda NMT 'Stop'
	//
	NmtFrame frame = {
		.command {NmtCommand::stop},
		.nodeId {remoteId}
	};

    transmitFrame(CobID::makeNMT(), &frame);
}


/// ---------------------------------------------------------------------------
/// @brief    Posar un node en estat 'pre-operational'.
/// @param    remoteId: Node destinatati
///
void NMTMaster::enterPreOperational(
	NodeID remoteId) {

	// Emet la comanda NMT 'Enter Pre-Operational'
	//
	NmtFrame frame = {
		.command {NmtCommand::enterPreOperational},
		.nodeId {remoteId}
	};

    transmitFrame(CobID::makeNMT(), &frame);
}


/// ---------------------------------------------------------------------------
/// @brief    Reseteja un node..
/// @param    remoteId: Node destinatati
///
void NMTMaster::resetNode(
	NodeID remoteId) {

	// Emet la comanda NMT 'Reset Node'
	//
	NmtFrame frame = {
		.command {NmtCommand::resetNode},
		.nodeId {remoteId}
	};

    transmitFrame(CobID::makeNMT(), &frame);
}


/// ---------------------------------------------------------------------------
/// @brief    Reseteja les comunicacions d'un node.
/// @param    remoteId: Node destinatati
///
void NMTMaster::resetCommunication(
	NodeID remoteId) {

	// Emet la comanda NMT 'Reset Comunication'
	//
	NmtFrame frame = {
		.command {NmtCommand::resetCommunication},
		.nodeId {remoteId}
	};

    transmitFrame(CobID::makeNMT(), &frame);
}


/// --------------------------------------------------------------------------------
/// @brief    Transmet una trama.
/// @param    cobId: El COBID.
/// @param    frame: Les dades.
///
void NMTMaster::transmitFrame(
    CobID cobId,
    const NmtFrame *frame) {

	if (_transmitFrameEventRaiser) {
		TransmitFrameEventArgs args = {
			.cobId {cobId},
			.frame {reinterpret_cast<const UInt8 *>(frame)},
			.frameSize {sizeof(NmtFrame)}
		};
		_transmitFrameEventRaiser(this, &args);
	}
}
