export module Eos.Services.CanOpen.NMTSlave;

export import Eos.Services.CanOpen.Module;

import Eos.Events;
import Eos.Result;
import Eos.Services.CanOpen._Types;
import Eos.Services.CanOpen.NMTCommon;
import Eos.Types;


export namespace eos {

    class NMTSlave final: public CanOpenModule {
        public:
            enum class CommandID {
                start,
                stop,
                enterPreOperational,
                resetNode,
                resetCommunication
            };
            struct CommandEventArgs {
                NodeID nodeId;
                CommandID commandId;
            };
            using CommandEventRaiser = EventRaiser<NMTSlave, CommandEventArgs>;
			using ICommandEvent = CommandEventRaiser::IEvent;
			template <typename Instance_> using CommandEvent = CommandEventRaiser::Event<Instance_>;

        private:
            enum class State {
                stop,
                active
            };

        private:
            State _state;
            CommandEventRaiser _commandEventRaiser;

        protected:
            StdResult onActivate() override;
            StdResult onDeactivate() override;
            StdResult onProcessFrame(CobID cobId, const UInt8 *frame, UInt32 frameSize) override;

        public:
            NMTSlave();

            StdResult enableCommandEvent(ICommandEvent &event);

            [[nodiscard ]] bool isActive() const override;
            [[nodiscard]] bool canProcessFrame(CobID cobId) const override;
    };
}


using namespace eos;


/// ---------------------------------------------------------------------------
/// @brief    Constructor.
///
NMTSlave::NMTSlave():
    _state {State::stop} {

}


/// ---------------------------------------------------------------------------
/// @brief    Habilita l'event 'Command'
/// @param    event: L'event.
/// @return   El resultat de l'operacio.
/// @remarks  Nomes es pot cridar quan el modul no esta actiu.
///
StdResult NMTSlave::enableCommandEvent(
    ICommandEvent &event) {

    if (isActive())
        return StdErrorCode::errorState;

    _commandEventRaiser.set(event, true);
    return StdErrorCode::ok;
}


/// ---------------------------------------------------------------------------
/// @brief    Comprova si el modul esta actiu.
/// @return   El resultat de la comprovacio.
///
bool NMTSlave::isActive() const {

    return _state != State::stop;
}


/// ---------------------------------------------------------------------------
/// @brief    Comprova si pot procesar la trama.
/// @param    cobId: El COBID
/// @return   El resultat de l'operacio.
///
bool NMTSlave::canProcessFrame(
    CobID cobId) const {

    return cobId.isNMT();
}


/// ---------------------------------------------------------------------------
/// @brief    Es crida per activar el modul.
/// @return   El resultat de l'operacio.
///
StdResult NMTSlave::onActivate() {

    _state = State::active;
    return StdErrorCode::ok;
}


/// ---------------------------------------------------------------------------
/// @brief    Es crida per desactivar el modul.
/// @return   El resultat de l'operacio.
///
StdResult NMTSlave::onDeactivate() {

    _state = State::stop;
    return StdErrorCode::ok;
}


/// ---------------------------------------------------------------------------
/// @brief    Procesa la trama.
/// @param    cobId: El COBID.
/// @param    frame: La trama.
/// @param    frameSize: Tamany de la trama en bytes.
/// @return   El resultst de l'operacio.
///
StdResult NMTSlave::onProcessFrame(
    CobID cobId,
    const UInt8 *frame,
    UInt32 frameSize) {

   if (frameSize != sizeof(NmtFrame))
        return StdErrorCode::errorParameter;

    auto f = reinterpret_cast<const NmtFrame*>(frame);

    CommandID commandId;
    switch (f->content.cs) {
        case NmtCS::start:
            commandId = CommandID::start;
            break;

        case NmtCS::stop:
            commandId = CommandID::stop;
            break;

        case NmtCS::enterPreOperational:
            commandId = CommandID::enterPreOperational;
            break;

        case NmtCS::resetNode:
            commandId = CommandID::resetNode;
            break;

        case NmtCS::resetCommunication:
            commandId = CommandID::resetCommunication;
            break;

        default:
            return StdErrorCode::error;
    }

    if (_commandEventRaiser) {
        CommandEventArgs args = {
            .nodeId {f->content.nodeId},
            .commandId {commandId}
        };
        _commandEventRaiser(this, &args);
    }

    return StdErrorCode::ok;
}
