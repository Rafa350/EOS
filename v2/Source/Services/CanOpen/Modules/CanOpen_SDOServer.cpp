export module Eos.Services.CanOpen.SDOServer;

export import Eos.Services.CanOpen.Module;

import Eos.Events;
import Eos.Services.CanOpen._Types;
import Eos.Services.CanOpen.Dictionary;
import Eos.Services.CanOpen.SDOCommon;
import Eos.Result;
import Eos.Types;


export namespace eos {

    class SDOServer final: public CanOpenModule {
        public:
            enum class WriteRequestResult {
                unknown,
                validated,
                written,
                error
            };
            struct WriteRequestEventArgs {
                UInt16 index;
                UInt8 subIndex;
                UInt32 offset;
                const UInt8 *data;
                UInt32 dataSize;
                WriteRequestResult result;
            };
    		using WriteRequestEventRaiser = EventRaiser<SDOServer, WriteRequestEventArgs>;
			using IWriteRequestEvent = WriteRequestEventRaiser::IEvent;
			template <typename Instance_> using WriteRequestEvent = WriteRequestEventRaiser::Event<Instance_>;

            enum class State {
                stop,
                waiting,
                downloadingSegment,
                downloadingBlock,
                uploadingSegment,
                uploadingBlock
            };

        private:
            NodeID const _nodeId;
            CanOpenDictionary * const _dictionary;
            State _state;
            CobID _rxCobId;
            CobID _txCobId;
            WriteRequestEventRaiser _writeRequestEventRaiser;

        private:
            void transmit(CobID cobId, const SdoFrame *frame);

            WriteRequestResult writeRequest(UInt16 index, UInt8 subIndex, UInt32 offset, const UInt8 *data, UInt32 dataSize);

            StdResult downloadInitiate(const SdoDownloadInitiateRequest *request);
            StdResult downloadSegment(const SdoDownloadSegmentRequest *request);

        protected:
            StdResult onProcessFrame(CobID cobId, const UInt8 *frame, UInt32 frameSize) override;
            StdResult onActivate() override;
            StdResult onDeactivate() override;

        public:
            SDOServer(NodeID nodeId, CanOpenDictionary *dictionary);

            StdResult enableWriteRequestEvent(IWriteRequestEvent &event);

            bool isActive() const override;

            State getState() const { return _state; }

            bool canProcessFrame(CobID cobId) const override;
    };
}


using namespace eos;


/// ---------------------------------------------------------------------------
/// @brief    Constructor.
/// @param    nodeId: Identificador del node.
/// @param    dictionat: El diccionari CanOpen
///
SDOServer::SDOServer(
    NodeID nodeId,
    CanOpenDictionary *dictionary):

    _nodeId {nodeId},
    _dictionary {dictionary},
    _state {State::stop} {

}


/// ---------------------------------------------------------------------------
/// @brief    Habilita l'event 'WriteRequest'.
/// @param    event: L'event.
/// @result   El resultat de l'operacio.
/// @remarks  Nomes es pot cridar quan el modul no esta actiu.
///
StdResult SDOServer::enableWriteRequestEvent(
    IWriteRequestEvent &event) {

    if (isActive())
        return StdErrorCode::errorState;

    _writeRequestEventRaiser.set(event, true);
    return StdErrorCode::ok;
}


/// ---------------------------------------------------------------------------
/// @brief    Es crida per activa el servidor.
/// @return   El resultatd e l'operacio.
///
StdResult SDOServer::onActivate() {

    UInt32 value;

    if (_dictionary->readU32(0x1200, 0x01, value))
        _rxCobId = CobID::make(value & 0x7FF);
    else
        _rxCobId = CobID::makeSDO(_nodeId);

    if (_dictionary->readU32(0x1200, 0x02, value))
        _txCobId = CobID::make(value & 0x7FF);
    else
        _txCobId = CobID::makeSDOr(_nodeId);

    _state = State::waiting;

    return StdErrorCode::ok;
}


/// ---------------------------------------------------------------------------
/// @brief    Es crida per desactiva el servidor
/// @return   True si tot es correcte.
///
StdResult SDOServer::onDeactivate() {

    _state = State::stop;

    return StdErrorCode::ok;
}


/// ---------------------------------------------------------------------------
/// @brief    Comprova si el modul PDSServer esta actiu.
/// @return   El resultat de l'operacio.
//
bool SDOServer::isActive() const {

    return _state != State::stop;
}


/// ---------------------------------------------------------------------------
/// @brief    Comprova si pot procesar una solicitut d'un client SDO
/// @param    cobId: El DOBID
/// @return   Trus si es posible.
///
bool SDOServer::canProcessFrame(
    CobID cobId) const {

    return cobId == _rxCobId;
}


/// ---------------------------------------------------------------------------
/// @brief    Procesa les solicituts del client SDO.
/// @param    frame: La trams.
/// @param    frameSize: Tamany de la trama en bytes.
/// @return   El resultat de l'operacio.
///
StdResult SDOServer::onProcessFrame(
    CobID cobId,
    const UInt8 *frame,
    UInt32 frameSize) {

    if (frameSize != sizeof(SdoFrame))
        return StdErrorCode::errorParameter;

    if (!isActive())
        return StdErrorCode::errorState;

    auto header = reinterpret_cast<const SdoRequestHeader*>(frame);

    switch (_state) {
        case State::waiting:
            switch (header->ccs) {
                case SdoCCS::initiateDownload:
                    return downloadInitiate(
                        reinterpret_cast<const SdoDownloadInitiateRequest*>(frame));
            }
            break;

        case State::downloadingSegment:
            switch (header->ccs) {
                case SdoCCS::downloadSegment:
                    return downloadSegment(
                        reinterpret_cast<const SdoDownloadSegmentRequest*>(frame));
            }
            break;

    }

    return StdErrorCode::errorState;
}


StdResult SDOServer::downloadInitiate(
    const SdoDownloadInitiateRequest *request) {

    auto errorCode = SdoError::none;

    // Comprova que la entrada existeixi
    //
    auto entryId = _dictionary->find(request->index, request->subIndex);
    if (entryId == CanOpenDictionary::invalidEntryId)
        errorCode = SdoError::objectDoesNotExistInDictionary;

    else {
        // Comprova que el tamany de dades conincideixi
        //
        auto dataSize = 4 - request->unusedBytes;
        auto entryType = _dictionary->getType(entryId);
        if (((entryType == CoType::u8) && (dataSize != sizeof(UInt8))) ||
            ((entryType == CoType::u16) && (dataSize != sizeof(UInt16))) ||
            ((entryType == CoType::u32) && (dataSize != sizeof(UInt32))))
            errorCode = SdoError::dataTypeDoesNotMatch;

        else {

            // Expedited download.
            //
            if (request->expedited) {

                auto result = writeRequest(
                    request->index,
                    request->subIndex,
                    0,
                    request->data,
                    dataSize);

                if (result == WriteRequestResult::error)
                    errorCode = SdoError::generalError;
            }

            // Segmented download.
            //
            else {

              //  _state = State::downloadingSegment;
            }
        }
    }

    SdoDownloadInitiateResponse response;
    response.index = request->index;
    response.subIndex = request->subIndex;
    if (errorCode == SdoError::none) {
        response.scs = SdoSCS::initiateDownload;
        response.reserved[0] = 0;
        response.reserved[1] = 0;
        response.reserved[2] = 0;
        response.reserved[3] = 0;
    }
    else {
        auto ec = (UInt32) errorCode;
        response.scs = SdoSCS::abort;
        response.reserved[0] = ec& 0xFF;
        response.reserved[1] = (ec >> 8) & 0xFF;
        response.reserved[2] = (ec >> 16) & 0xFF;
        response.reserved[3] = (ec >> 24) & 0xFF;
    }

    transmit(_txCobId, reinterpret_cast<const SdoFrame*>(&response));

    return errorCode == SdoError::none ? StdErrorCode::ok : StdErrorCode::error;
}


StdResult SDOServer::downloadSegment(
    const SdoDownloadSegmentRequest *request) {

    return StdErrorCode::errorUnsupported;
}


/// ---------------------------------------------------------------------------
/// @brief    Solicita l'escriptura en el diccionari
/// @param    index: L'index de l'entrada.
/// @param    subIndex: El subindex.
/// @param    offset: Offset
/// @param    data: Les dades.
/// @param    dataSize: Tamany de les dades en bytes.
///
SDOServer::WriteRequestResult SDOServer::writeRequest(
    UInt16 index,
    UInt8 subIndex,
    UInt32 offset,
    const UInt8 *data,
    UInt32 dataSize) {

    if (_writeRequestEventRaiser) {
        WriteRequestEventArgs args = {
            .index {index},
            .subIndex {subIndex},
            .offset {offset},
            .data {data},
            .dataSize {dataSize},
            .result {WriteRequestResult::unknown}
        };
        _writeRequestEventRaiser(this, &args);

        return args.result;
    }

    return WriteRequestResult::unknown;
}


/// ---------------------------------------------------------------------------
/// @brief    Transmet una trama.
/// @param    cobId: El COBID.
/// @param    frame: La trama.
///
void SDOServer::transmit(
    CobID cobId,
    const SdoFrame *frame) {

    transmitFrame(cobId, reinterpret_cast<const UInt8*>(frame), sizeof(SdoFrame));
}
