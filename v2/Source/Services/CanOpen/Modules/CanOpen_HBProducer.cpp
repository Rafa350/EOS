export module Eos.Services.CanOpen.HBProducer;

export import Eos.Services.CanOpen.Module;

import Eos.Events;
import Eos.Result;
import Eos.Services.CanOpen._Types;
import Eos.Services.CanOpen.Dictionary;
import Eos.Services.CanOpen.HBCommon;
import Eos.System.Core.Ticks;
import Eos.System.Core.Timer;
import Eos.Types;


export namespace eos {

    class HBProducer final: public CanOpenModule {
        private:
            enum class State {
                stop,
                active
            };

        private:
            NodeID const _nodeId;
            CanOpenDictionary * const _dictionary;
            State _state;
			Timer::Event<HBProducer> _timer_notificationEvent;
            Timer _timer;
            NodeState _nodeState;

        private:
			void timer_notificationEventHandler(Timer *timer, Timer::EventArgs *args);
            void transmit(const HbFrame *frame);

        protected:
            StdResult onActivate() override;
            StdResult onDeactivate() override;

        public:
            HBProducer(NodeID nodeId, CanOpenDictionary *dictionary);

            [[nodiscard]] bool isActive() const override;

            [[nodiscard]] State getState() const { return _state; }

            StdResult notifyNodeInitialized();
            StdResult notifyNodeStateChanged(NodeState nodeState);
    };
}


using namespace eos;


/// ---------------------------------------------------------------------------
/// @brief    Constructor.
/// @param    nodeId: El identificadsor del node.
/// @param    dictionary: El diccionari CanOpen.
///
HBProducer::HBProducer(
    NodeID nodeId,
    CanOpenDictionary *dictionary):

    _nodeId {nodeId},
    _dictionary {dictionary},
    _state {State::stop},
    _timer_notificationEvent {*this, &HBProducer::timer_notificationEventHandler},
    _timer {Timer::Mode::autoRestart, nullptr, _timer_notificationEvent} {

}


/// ---------------------------------------------------------------------------
/// @brief    Comprova si el modul es actiu.
/// @return   El resultat de l'operacio.
///
bool HBProducer::isActive() const {

    return _state != State::stop;
}


/// ---------------------------------------------------------------------------
/// @brief    Es crida per activar el modul HBProducer.
/// @return   El resultat de l'operacio.
///
StdResult HBProducer::onActivate() {

    UInt16 interval;
    if (!_dictionary->readU16(0x1017, 0, interval) || interval == 0)
        return StdErrorCode::errorParameter;

    if (!_timer.start(Ticks::fromMiliseconds(interval), Ticks::fromMiliseconds(100)))
        return StdErrorCode::timeout;

    _state = State::active;

    return StdErrorCode::ok;
}


/// ---------------------------------------------------------------------------
/// @brief    Es crida per desactivar el modul HBProducer.
/// @return   True si tot es correcte.
///
StdResult HBProducer::onDeactivate() {

    _state = State::stop;

    return StdErrorCode::ok;
}


/// ---------------------------------------------------------------------------
/// @brief    Notifica al modul que el node ha estat inicialitzat.
/// @return   El resultat de l'operacio.
///
StdResult HBProducer::notifyNodeInitialized() {

    if (!isActive())
        return StdErrorCode::errorState;

    HbFrame frame = {
        .content {
            .state {HbState::bootup}
        }
    };
    transmit(&frame);

    return StdErrorCode::ok;
}


/// ---------------------------------------------------------------------------
/// @brief    Notifica al modul que ha canviat l'estat del node.
/// @param    nodeState: L'estat del node.
/// @return   El resultat de l'operacio.
///
StdResult HBProducer::notifyNodeStateChanged(
    NodeState nodeState) {

    if (!isActive())
        return StdErrorCode::errorState;

    if (_nodeState != nodeState) {
        _nodeState = nodeState;
    }

    return StdErrorCode::ok;
}


/// ---------------------------------------------------------------------------
/// @brief    Transmet la trama.
/// @param    frame: La trama.
///
void HBProducer::transmit(
    const HbFrame *frame) {

    transmitFrame(
        CobID::makeHeartbeat(_nodeId),
        reinterpret_cast<const UInt8*>(frame),
        sizeof(HbFrame));
}


/// ---------------------------------------------------------------------------
/// @brief    Es crida en el timeout del timer. Atencio ISR.
/// @param    sender: Remitent del event.
/// @param    args: Parametres del event.
///
void HBProducer::timer_notificationEventHandler(
    Timer *sender,
    Timer::EventArgs *args) {

    if (_state == State::active) {

        HbFrame frame;
        switch (_nodeState) {
            case NodeState::stop:
                frame.content.state = HbState::stop;
                break;

            case NodeState::preOperational:
                frame.content.state = HbState::preOperational;
                break;

            case NodeState::operational:
                frame.content.state = HbState::operational;
                break;

            default:
                return;
        }

        transmit(&frame);
    }
}
