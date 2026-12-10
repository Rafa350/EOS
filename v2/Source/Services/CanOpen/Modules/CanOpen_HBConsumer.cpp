export module Eos.Services.CanOpen.HBConsumer;

export import Eos.Services.CanOpen.Module;

import Eos.Events;
import Eos.Result;
import Eos.Services.CanOpen._Types;
import Eos.Services.CanOpen.HBCommon;
import Eos.Types;


export namespace eos {

    class HBConsumer: public CanOpenModule {
        public:
            enum class BeatState {
                bootup,
                stop,
                preOperational,
                operational
            };
            struct BeatReceivedEventArgs {
                NodeID nodeId;
                BeatState state;
            };
            using BeatReceivedEventRaiser = EventRaiser<HBConsumer, BeatReceivedEventArgs>;
            using IBeatReceivedEvent = BeatReceivedEventRaiser::IEvent;
            template <typename Instance_> using BeatReceivedEvent = BeatReceivedEventRaiser::Event<Instance_>;

        private:
            enum class State {
                stop,
                active
            };

        private:
            State _state;
            BeatReceivedEventRaiser _beatReceivedEventRaiser;

        protected:
            StdResult onActivate() override;
            StdResult onDeactivate() override;
            StdResult onProcessFrame(CobID cobId, const UInt8 *frame, UInt32 frameSize) override;

        public:
            HBConsumer();

            StdResult enableBeatReceivedEvent(IBeatReceivedEvent &event);

            [[nodiscard]] bool isActive() const override;
            [[nodiscard]] bool canProcessFrame(CobID cobId) const override;
    };
}


using namespace eos;


/// ---------------------------------------------------------------------------
/// @brief    Constructor.
///
HBConsumer::HBConsumer():
    _state {State::stop} {

}


/// ---------------------------------------------------------------------------
/// @brief    Habilita l'event 'BeatReceived'.
/// @param    event: L'event.
/// @return   El resultat de l'operacio.
/// @remarks  Nomes es pot cridar quan el modul no esta actiu.
///
StdResult HBConsumer::enableBeatReceivedEvent(
    IBeatReceivedEvent &event) {

    if (isActive())
        return StdErrorCode::errorState;

    _beatReceivedEventRaiser.set(event, true);
    return StdErrorCode::ok;
}


/// ---------------------------------------------------------------------------
/// @brief    Comprova si el modul esta actiu.
/// @return   El resultat de la comprovacio.
///
bool HBConsumer::isActive() const {

    return _state != State::stop;
}


/// ---------------------------------------------------------------------------
/// @brief    Comprova si pot procesar la trama.
/// @param    cobId: El COBID
/// @return   True si la pot procesar.
///
bool HBConsumer::canProcessFrame(
    CobID cobId) const {

    return cobId.isHeartbeat();
}


/// ---------------------------------------------------------------------------
/// @brief    Es crida per activar el modul.
/// @return   El resultat de l'operacio.
///
StdResult HBConsumer::onActivate() {

    _state = State::active;

    return StdErrorCode::ok;
}


/// ---------------------------------------------------------------------------
/// @brief    Es crida per desactivar el modul.
/// @return   El resultat de l'operacio.
///
StdResult HBConsumer::onDeactivate() {

    _state = State::stop;

    return StdErrorCode::ok;
}


/// ---------------------------------------------------------------------------
/// @brief    Procesa la trama.
/// @param    cobId: El COBID.
/// @param    frame: La sequencia de bytes de la trama.
/// @param    frameSize: El nombre de bytes de la trama.
/// @return   El resultat de l'operacio.
///
StdResult HBConsumer::onProcessFrame(
    CobID cobId,
    const UInt8 *frame,
    UInt32 frameSize) {

    if (frameSize != sizeof(HbFrame))
        return StdErrorCode::errorParameter;

    if (!_beatReceivedEventRaiser)
        return StdErrorCode::errorState;

    auto f = reinterpret_cast<const HbFrame*>(frame);

    BeatReceivedEventArgs args;
    args.nodeId = cobId.nodeId();

    switch (f->content.state) {
        case HbState::bootup:
            args.state = BeatState::bootup;
            break;

        case HbState::stop:
            args.state = BeatState::stop;
            break;

        case HbState::operational:
            args.state = BeatState::operational;
            break;

        case HbState::preOperational:
            args.state = BeatState::preOperational;
            break;
    }

    _beatReceivedEventRaiser(this, &args);

    return StdErrorCode::ok;
}
