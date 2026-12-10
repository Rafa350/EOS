export module Eos.Services.CanOPen.PDOConsumer;

export import Eos.Services.CanOpen.Module;

import Eos.Events;
import Eos.Result;
import Eos.Services.CanOpen._Types;
import Eos.Services.CanOpen.Dictionary;
import Eos.Types;


export namespace eos {

    class PDOConsumer: public CanOpenModule {
        public:
			struct PDOReceivedEventArgs {
				CobID cobId;
				const UInt8 *data;
				UInt32 dataSize;
			};
			using PDOReceivedEventRaiser = EventRaiser<PDOConsumer, PDOReceivedEventArgs>;
			using IPDOReceivedEvent = PDOReceivedEventRaiser::IEvent;
			template <typename Instance_> using PDOReceivedEvent = PDOReceivedEventRaiser::Event<Instance_>;

        private:
            enum class State {
                stop,
                active
            };

        private:
            CanOpenDictionary * const _dictionary;
            State _state;
            PDOReceivedEventRaiser _pdoReceivedEventRaiser;

        protected:
            StdResult onActivate() override;
            StdResult onDeactivate() override;
            StdResult onProcessFrame(CobID cobId, const UInt8 *frame, UInt32 frameSize) override;

        public:
            PDOConsumer(CanOpenDictionary *dictionary);

            StdResult enablePDOReceivedEvent(IPDOReceivedEvent &event);

            [[nodiscard]] bool isActive() const override;
            [[nodiscard]] bool canProcessFrame(CobID cobId) const override;
    };
}


using namespace eos;


/// ---------------------------------------------------------------------------
/// @brief    Constructor.
/// @param    dictionary: El diccionari
///
PDOConsumer::PDOConsumer(
    CanOpenDictionary *dictionary):

    _dictionary {dictionary},
    _state {State::stop} {

}


/// ---------------------------------------------------------------------------
/// @brief    Habilita l'event 'PDOReceived'
/// @param    event: L'event.
///
StdResult PDOConsumer::enablePDOReceivedEvent(
    IPDOReceivedEvent &event) {

    if (isActive())
        return StdErrorCode::errorState;

    _pdoReceivedEventRaiser.set(event, true);
    return StdErrorCode::ok;
}


/// ---------------------------------------------------------------------------
/// @brief    Es crida per activar el modul.
/// @return   El resultat de l'operacio.
///
StdResult PDOConsumer::onActivate() {

    _state = State::active;

    return StdErrorCode::ok;
}


/// ---------------------------------------------------------------------------
/// @brief    Es crida per desactivar el modul.
/// @return   El resultat de l'operacio.
///
StdResult PDOConsumer::onDeactivate() {

    _state = State::stop;

    return StdErrorCode::ok;
}


/// ---------------------------------------------------------------------------
/// @brief    Comprova si el modul esta actiu.
/// @return   El resultat de la comprovacio.
///
bool PDOConsumer::isActive() const {

    return _state == State::active;
}


/// ---------------------------------------------------------------------------
/// @brief    Comprova si pot procesar la trama.
/// @param    cobId: El COBID.
/// @return   El resultat de l'operacio.
///
bool PDOConsumer::canProcessFrame(
    CobID cobId) const {

    for (UInt8 pdoId = 0; pdoId < 4; pdoId++) {
        auto entryId = _dictionary->find(0x1400 + pdoId, 0x01);
        if (entryId != CanOpenDictionary::invalidEntryId) {
            UInt32 value;
            _dictionary->readU32(entryId, value);
            if (cobId == CobID::make(value))
                return true;
        }
    }

    return false;
}


/// ---------------------------------------------------------------------------
/// @brief    Es crida al procesar la trama.
/// @param    cobId: El COBID.
/// @param    frame: Sequencia de bytes de la trama.
/// @param    frameSize: Talamy en butes de la trama.
/// @return   El resultatd e l'operacio.
///
StdResult PDOConsumer::onProcessFrame(
    CobID cobId,
    const UInt8 *frame,
    UInt32 frameSize) {

    if (_pdoReceivedEventRaiser) {
        PDOReceivedEventArgs args = {
            .cobId {cobId},
            .data { frame},
            .dataSize {frameSize}
        };
        _pdoReceivedEventRaiser(this, &args);
    }

    return StdErrorCode::ok;
}
