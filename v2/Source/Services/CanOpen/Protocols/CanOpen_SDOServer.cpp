export module Eos.Services.CanOpen.SDOServer;

import Eos.Events;
import Eos.Services.CanOpen._Types;
import Eos.Services.CanOpen.Dictionary;
import Eos.Services.CanOpen.SDOCommon;
import Eos.Result;
import Eos.Types;


export namespace eos {

    class SDOServer final: private NonCopyableClass {
        public:
            struct TransmitFrameEventArgs {
                CobID cobId;
                const UInt8 *frame;
                UInt32 frameSize;
            };
    		using TransmitFrameEventRaiser = EventRaiser<SDOServer, TransmitFrameEventArgs>;
			using ITransmitFrameEvent = TransmitFrameEventRaiser::IEvent;
			template <typename Instance_> using TransmitFrameEvent = TransmitFrameEventRaiser::Event<Instance_>;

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
                stoped,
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
            TransmitFrameEventRaiser _transmitFrameEventRaiser;
            WriteRequestEventRaiser _writeRequestEventRaiser;

        private:
            void transmitFrame(CobID cobId, const SdoFrame *frame);
            WriteRequestResult writeRequest(UInt16 index, UInt8 subIndex, UInt32 offset, const UInt8 *data, UInt32 dataSize);

            bool downloadInitiate(const SdoDownloadInitiateRequest *request);
            bool downloadSegment(const SdoDownloadSegmentRequest *request);

        public:
            SDOServer(NodeID nodeId, CanOpenDictionary *dictionary);

            void enableTransmitFrameEvent(ITransmitFrameEvent &event) {
                _transmitFrameEventRaiser.enable(event);
            }

            void enableWriteRequestEvent(IWriteRequestEvent &event) {
                _writeRequestEventRaiser.enable(event);
            }

            bool start();
            bool stoped();
            State getState() const { return _state; }

            bool canProcessClientRequest(CobID cobId) const;
            bool processClientRequest(const SdoFrame *frame);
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
    _state {State::stoped} {
}


/// ---------------------------------------------------------------------------
/// @brief    Activa el servidor.
/// @return   True si tot es correcte.
///
bool SDOServer::start() {

    if (_state == State::stoped) {

        UInt32 rxCobId;
        if (!_dictionary->readU32(0x1200, 0x01, rxCobId))
            rxCobId = CobID::baseSDO + _nodeId;

        UInt32 txCobId;
        if (!_dictionary->readU32(0x1200, 0x02, txCobId))
            txCobId = CobID::baseSDOr + _nodeId;

        _rxCobId = CobID::make(rxCobId & 0x7FF);
        _txCobId = CobID::make(txCobId & 0x7FF);
        _state = State::waiting;
    }

    return _state == State::waiting;
}


/// ---------------------------------------------------------------------------
/// @brief    Desactiva el servidor
/// @return   True si tot es correcte.
///
bool SDOServer::stoped() {

    if (_state == State::waiting)
        _state = State::stoped;

    return _state == State::stoped;
}


/// ---------------------------------------------------------------------------
/// @brief    Comprova si pot procesar una solicitut d'un client SDO
/// @param    cobId: El DOBID
/// @return   Trus si es posible.
///
bool SDOServer::canProcessClientRequest(
    CobID cobId) const {

    return (cobId == _rxCobId) && (_state != State::stoped);
}


/// ---------------------------------------------------------------------------
/// @brief    Procesa les solicituts del client SDO.
/// @param    frame: La trams.
/// @param    frameSize: Tamany de la trama en bytes.
/// @return   True si tot es correcte.
///
bool SDOServer::processClientRequest(
    const SdoFrame *frame) {

    switch (_state) {
        case State::waiting:
            switch (frame->requestHeader.ccs) {
                case SdoCCS::initiateDownload:
                    return downloadInitiate(&frame->downloadInitiateRequest);
            }
            break;

        case State::downloadingSegment:
            switch (frame->requestHeader.ccs) {
                case SdoCCS::downloadSegment:
                    return downloadSegment(&frame->downloadSegmentRequest);
            }
            break;

    }

    return false;
}


bool SDOServer::downloadInitiate(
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

    transmitFrame(_txCobId, reinterpret_cast<const SdoFrame*>(&response));

    return true;
}


bool SDOServer::downloadSegment(
    const SdoDownloadSegmentRequest *request) {

    return true;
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
void SDOServer::transmitFrame(
    CobID cobId,
    const SdoFrame *frame) {

    if (_transmitFrameEventRaiser) {
        TransmitFrameEventArgs args = {
            .cobId {cobId},
            .frame {reinterpret_cast<const UInt8*>(frame)},
            .frameSize {sizeof(SdoFrame)}
        };
        _transmitFrameEventRaiser(this, &args);
    }
}
