export module Eos.Services.CanOpen.NMTMaster;

export import Eos.Services.CanOpen.Module;

import Eos.Events;
import Eos.Result;
import Eos.Services.CanOpen._Types;
import Eos.Services.CanOpen.NMTCommon;
import Eos.Types;


export namespace eos {

    class NMTMaster final: public CanOpenModule {
		private:
			enum class State {
				stop,
				active
			};

		private:
			State _state;

        private:
            void transmit(CobID cobId, const NmtFrame *frame);

		protected:
			StdResult onActivate() override;
			StdResult onDeactivate() override;

        public:
            NMTMaster();

			bool isActive() const override;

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
NMTMaster::NMTMaster():
	_state {State::stop} {

}


/// ---------------------------------------------------------------------------
/// @brief    Es crida per activar el modul.
/// @return   El resultatd e l'operacio.
///
StdResult NMTMaster::onActivate() {

	_state = State::active;

	return StdErrorCode::ok;
}


/// ---------------------------------------------------------------------------
/// @brief    Es crida per desactivar el modul.
/// @return   El resultatd e l'operacio.
///
StdResult NMTMaster::onDeactivate() {

	_state = State::stop;

	return StdErrorCode::ok;
}


/// ---------------------------------------------------------------------------
/// @brief    Comprova si el modul esta actiu.
/// @return   El resultat de la comprovacio.
///
bool NMTMaster::isActive() const {

	return _state != State::stop;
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
		.content {
			.cs {NmtCS::start},
			.nodeId {remoteId}
		}
	};

    transmit(CobID::makeNMT(), &frame);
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
		.content {
			.cs {NmtCS::stop},
			.nodeId {remoteId}
		}
	};

    transmit(CobID::makeNMT(), &frame);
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
		.content {
			.cs {NmtCS::enterPreOperational},
			.nodeId {remoteId}
		}
	};

    transmit(CobID::makeNMT(), &frame);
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
		.content {
			.cs {NmtCS::resetNode},
			.nodeId {remoteId}
		}
	};

    transmit(CobID::makeNMT(), &frame);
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
		.content {
			.cs {NmtCS::resetCommunication},
			.nodeId {remoteId}
		}
	};

    transmit(CobID::makeNMT(), &frame);
}


/// --------------------------------------------------------------------------------
/// @brief    Transmet una trama.
/// @param    cobId: El COBID.
/// @param    frame: Les dades.
///
void NMTMaster::transmit(
    CobID cobId,
    const NmtFrame *frame) {

	transmitFrame(
		cobId,
		reinterpret_cast<const UInt8*>(frame),
		sizeof(NmtFrame));
}
