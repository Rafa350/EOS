export module Eos.Services.CanOpen.Module;

import Eos.Events;
import Eos.Result;
import Eos.Services.CanOpen._Types;
import Eos.System.Collections.IntrusiveForwardList;
import Eos.Types;


export namespace eos {

    class CanOpenModule;

    using CanOpenModuleList = IntrusiveForwardList<CanOpenModule, 0>;
    using CanOpenModuleItem = IntrusiveForwardListItem<CanOpenModule, 0>;

    class CanOpenModule: private NonCopyableClass, public CanOpenModuleItem {
        public:
            struct TransmitFrameEventArgs {
                CobID cobId;
                const UInt8 *frame;
                UInt32 frameSize;
            };
    		using TransmitFrameEventRaiser = EventRaiser<CanOpenModule, TransmitFrameEventArgs>;
			using ITransmitFrameEvent = TransmitFrameEventRaiser::IEvent;
			template <typename Instance_> using TransmitFrameEvent = TransmitFrameEventRaiser::Event<Instance_>;

        private:
            TransmitFrameEventRaiser _transmitFrameEventRaiser;

        protected:
            virtual StdResult onActivate();
            virtual StdResult onDeactivate();
            virtual StdResult onTransmitFrame(CobID cobId, const UInt8 *frame, UInt32 frameSize);
            virtual StdResult onProcessFrame(CobID cobId, const UInt8 *frame, UInt32 frameSize);

        public:
            virtual ~CanOpenModule() = default;

            StdResult enableTransmitFrameEvent(ITransmitFrameEvent &event);

            StdResult activate();
            StdResult deactivate();
            [[nodiscard]] virtual bool isActive() const;

            StdResult transmitFrame(CobID cobId, const UInt8 *frame, UInt32 frameSize);

            [[nodiscard]] virtual bool canProcessFrame(CobID cobId) const;
            StdResult processFrame(CobID cobId, const UInt8 *frame, UInt32 frameSize);
    };
}


using namespace eos;


/// ---------------------------------------------------------------------------
/// @brief    Habilita l'event 'TransmitFrame'
/// @param    event: L'event.
/// @return   El resultat de l'operacio.
/// @remarks  Nomes es pot cridar quent el modul no esta actiu.
///
StdResult CanOpenModule::enableTransmitFrameEvent(
    ITransmitFrameEvent &event) {

    if (isActive())
        return StdErrorCode::errorState;

    _transmitFrameEventRaiser.set(event, true);
    return StdErrorCode::ok;
}


/// ---------------------------------------------------------------------------
/// @brief    Activa el modul. Fa totes les comprovacions d'estat i crida a
///           al metode virtual 'onActivate()'
/// @return   El resultat de l'operacio.
///
StdResult CanOpenModule::activate() {

    if (isActive())
        return StdErrorCode::errorState;
    else
        return onActivate();
}


/// ---------------------------------------------------------------------------
/// @brief    Desactiva el modul. Fa totes les comprovacions d'estat i
///           crida al metode virtual 'onDeactivate()'
/// @return   El resultat de l'operacio.
///
StdResult CanOpenModule::deactivate() {

    if (!isActive())
        return StdErrorCode::errorState;
    else
        return onDeactivate();
}


/// ---------------------------------------------------------------------------
/// @brief    Comprova si el modul es actiu.
/// @return   El resultat de l'operacio.
///
bool CanOpenModule::isActive() const {

    return false;
}


/// ---------------------------------------------------------------------------
/// @brief    Transmet una trama. Fa toites les comprovacions i si es correcte,
///           crida al metode virtual 'onTRansmitFRame()'
/// @param    cobId: El COBID
/// @param    frame: La sequencia de bytes de la trama.
/// @param    frameSize: El nombre de bytes de la trama.
/// @return   El resultat de l'operacio
///
StdResult CanOpenModule::transmitFrame(
    CobID cobId,
    const UInt8 *frame,
    UInt32 frameSize) {

    if ((frame == nullptr) || (frameSize == 0))
        return StdErrorCode::errorParameter;

    if (!isActive() )
        return StdErrorCode::errorState;

    return onTransmitFrame(cobId, frame, frameSize);
}


/// ---------------------------------------------------------------------------
/// @brief    Comprova si es pot procesar una trama amb el COBID espeficicat.
/// @param    cobId: El COBID
/// @return   El resultat de l'operacio.
///
bool CanOpenModule::canProcessFrame(
    CobID cobId) const {

    return false;
}


/// ---------------------------------------------------------------------------
/// @brief    Procesa una trama. Fa totes les comprovacions i si tot es
///           corrente, crida al metode virtual 'onProcessFRame()'.
/// @param    cobId: El COBID
/// @param    frame: Sequencia de bytes de la trama.
/// @param    frameSize: Nombre de bytes en la trama.
/// @return   El resultat de l'operacio.
///
StdResult CanOpenModule::processFrame(
    CobID cobId,
    const UInt8 *frame,
    UInt32 frameSize) {

    if ((frame == nullptr) || (frameSize == 0))
        return StdErrorCode::errorParameter;

    if (!canProcessFrame(cobId))
        return StdErrorCode::errorUnsupported;

    if (!isActive())
        return StdErrorCode::errorState;

    return onProcessFrame(cobId, frame, frameSize);
}


/// ---------------------------------------------------------------------------
/// @brief    Es crida per activar el modul.
/// @return   El resultat de l'operacio.
///
StdResult CanOpenModule::onActivate() {

    return StdErrorCode::errorUnsupported;
}


/// ---------------------------------------------------------------------------
/// @brief    Es crida per desactivar el modul.
/// @return   El resultat de l'operacio.
///
StdResult CanOpenModule::onDeactivate() {

    return StdErrorCode::errorUnsupported;
}


/// ---------------------------------------------------------------------------
/// @brief    Transmet una trama.
/// @param    cobId: El COBID
/// @param    frame: La sequencia de bytes de la trama.
/// @param    frameSize: El nombre de bytes de la trama.
/// @return   El resultat de l'operacio
///
StdResult CanOpenModule::onTransmitFrame(
    CobID cobId,
    const UInt8 *frame,
    UInt32 frameSize) {

    if ((frame == nullptr) || (frameSize == 0))
        return StdErrorCode::errorParameter;

    if (!_transmitFrameEventRaiser)
        return StdErrorCode::errorState;

    TransmitFrameEventArgs args = {
        .cobId {cobId},
        .frame {frame},
        .frameSize {frameSize}
    };
    _transmitFrameEventRaiser(this, &args);

    return StdErrorCode::ok;
}


/// ---------------------------------------------------------------------------
/// @brief    Procesa una trama.
/// @param    cobId: El COBID
/// @param    frame: Sequencia de bytes de la trama.
/// @param    frameSize: Nombre de bytes en la trama.
/// @return   El resultat de l'operacio.
///
StdResult CanOpenModule::onProcessFrame(
    CobID cobId,
    const UInt8 *frame,
    UInt32 frameSize) {

    return StdErrorCode::errorUnsupported;
}
