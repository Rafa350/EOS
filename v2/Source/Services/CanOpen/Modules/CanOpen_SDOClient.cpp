module;

#include <cstring>
#include <type_traits>


export module Eos.Services.CanOpen.SDOClient;

export import Eos.Services.CanOpen.Module;

import Eos.Concepts;
import Eos.Services.CanOpen._Types;
import Eos.Services.CanOpen.Protocol;
import Eos.Services.CanOpen.SDOCommon;
import Eos.Result;
import Eos.Types;


export namespace eos {

    class SDOClient final: public CanOpenModule {
        private:
            enum class State {
                stop,
                idle,
                uploadingExpedited,
                uploadingSegment,
                uploadingBlock,
                downloadingExpedited,
                downloadingSegment,
                downloadingBlock
            };

            struct TxContext {
                CobID cobId;
                UInt16 index;
                UInt8 subIndex;
                bool toggle;
                const UInt8 *ptr;
                const UInt8 *ptrEnd;
            };

        private:
            State _state;
            TxContext _txContext;

        private:
            void transmit(CobID cobId, const SdoFrame *frame);

            StdResult downloadExpeditedResponse(const SdoDownloadInitiateResponse *response);
            StdResult downloadSegmentResponse(const SdoDownloadSegmentResponse *response);

            //void uploadExpeditedResponse(const SdoUploadInitiateResponse *response);
            //void uploadSegmentResponse(const SdoUploadSegmentResponse *response);

        protected:
            StdResult onActivate() override;
            StdResult onDeactivate() override;
            StdResult onProcessFrame(CobID cobId, const UInt8 *frame, UInt32 frameSize) override;

        public:
            SDOClient();

            template <typename T_>
                requires (sizeof(T_) <= 4) && (std::is_trivially_copyable_v<T_> == true)
                StdResult download(CobID cobId, UInt16 index, UInt8 subIndex, T_ data);
            StdResult download(CobID cobId, UInt16 index, UInt8 subIndex, const UInt8 *data, UInt32 dataLength);

            template <typename T_>
                requires (sizeof(T_) <= 4) && (std::is_trivially_copyable_v<T_> == true)
                StdResult upload(CobID cobId, UInt16 index, UInt8 subIndex, T_ &data);
            StdResult upload(CobID cobId, UInt16 index, UInt8 subIndex, const UInt8 *data, UInt32 dataLength);

            StdResult abort(SdoError errorCode);
            SdoError lastError() const;

            bool isBusy() const;
            bool isActive() const override;
            bool canProcessFrame(CobID cobId) const override;
    };
}


using namespace eos;


/// ---------------------------------------------------------------------------
/// @brief    Contructor.
///
SDOClient::SDOClient() :
    _state {State::stop} {

}


/// ---------------------------------------------------------------------------
/// @brief    Comprova si el modul esta actiu.
/// @return   El resultat de la comprovacio.
///
bool SDOClient::isActive() const {

    return _state != State::stop;
}


bool SDOClient::isBusy() const {

    return _state != State::idle;
}


/// ---------------------------------------------------------------------------
/// @brief    Comprova si pot procesar la resposta.
/// @param    cobId: El COBID
/// @return   True si la pot procesar.
///
bool SDOClient::canProcessFrame(
    CobID cobId) const {

    return cobId.isSDOr();
}


StdResult SDOClient::onActivate() {

    _state = State::idle;
    return StdErrorCode::ok;
}


StdResult SDOClient::onDeactivate() {

    // Comprova que no hagin transferencies en marxa
    //
    if (isBusy())
        return StdErrorCode::errorState;

    _state = State::stop;
    return StdErrorCode::ok;
}


/// ---------------------------------------------------------------------------
/// @brief    Procesa les respostes del servidor SDO
/// @param    response: La resposta.
/// @return   El resultat de l'operacio.
///
StdResult SDOClient::onProcessFrame(
    CobID cobId,
    const UInt8 *frame,
    UInt32 frameSize) {

    if (frameSize != sizeof(SdoFrame))
        return StdErrorCode::errorParameter;

    switch (_state) {
        case State::downloadingExpedited:
            return downloadExpeditedResponse(reinterpret_cast<const SdoDownloadInitiateResponse*>(frame));

        case State::downloadingSegment:
            return downloadSegmentResponse(reinterpret_cast<const SdoDownloadSegmentResponse*>(frame));
/*
        case State::downloadingBlock:
            downloadNextBlockResponse();
            return SDOClientErrorCode::error;

        case State::uploadingExpedited:
            uploadExpeditedResponse();
            return SDOClientErrorCode::error;

        case State::uploadingSegment:
            uploadSegmentResponse();
            return SDOClientErrorCode::error;

        case State::uploadingBlock:
            uploadBlockResponse();
            return SDOClientErrorCode::error;
*/
        default:
            return StdErrorCode::errorState;
    }
}


/// ---------------------------------------------------------------------------
/// @brief    Transmissio de dades cap a un servidor SDO.
///           Aquesta versio genera una trasmisio expeditiva i serveis per
///           tot tipus de valors enters.
/// @tparam   T_: Tipus de dades (Entre 1 i 4 bytes de longitut suportada)
/// @param    cobId: El COBID del servidor SDO
/// @param    index: L'index de l'entrada del disccionari
/// @param    subIndex: El subindex
/// @param    data: Les dades a transmetre.
/// @return   El resultat de l'operacio.
///
template <typename T_>
requires (sizeof(T_) <= 4) && (std::is_trivially_copyable_v<T_> == true)
StdResult SDOClient::download(
    CobID cobId,
    UInt16 index,
    UInt8 subIndex,
    T_ data) {

    static_assert(std::is_trivially_copyable_v<T_> == true);

    if (_state != State::idle)
        return StdErrorCode::busy;

    SdoDownloadInitiateRequest request;
    std::memset(&request, 0, sizeof(request));
    request.ccs         = SdoCCS::initiateDownload;
    request.withSize    = true;
    request.expedited   = true;
    request.unusedBytes = 4 - sizeof(T_);
    request.index       = index;
    request.subIndex    = subIndex;
    std::memcpy(request.data, &data, sizeof(data));

    transmit(cobId, reinterpret_cast<const SdoFrame*>(&request));

    _state = State::downloadingExpedited;

    return StdErrorCode::ok;
}


/// ---------------------------------------------------------------------------
/// @brief    Transmissio de dades cap al servidor SDO.
/// @param    cobId: El COBID del servidos SDO.
/// @param    index: Index de la entrada del diccionari.
/// @param    subIndex: Subindex de l'entrada del diccionari.
/// @param    data: Dades a transmetre.
/// @param    dataSize: Tamany en bytes de les dades a transmetre.
/// @return   El resultat de l'operacio.
///
StdResult SDOClient::download(
    CobID cobId,
    UInt16 index,
    UInt8 subIndex,
    const UInt8 *data,
    UInt32 dataSize) {

    if (_state != State::idle)
        return StdErrorCode::busy;

    if ((data == nullptr) || (dataSize == 0))
        return StdErrorCode::errorParameter;

    _txContext.cobId = cobId;
    _txContext.ptr = data;
    _txContext.ptrEnd = data + (dataSize * sizeof(UInt8));

    // Si la longitut esta entre 0 i 4, utilitza la transmissio expeditiva
    //
    if (dataSize <= 4) {

        SdoDownloadInitiateRequest request;
        std::memset(&request, 0, sizeof(request));
        request.withSize    = true;
        request.expedited   = true;
        request.unusedBytes = 4 - dataSize;
        request.index       = index;
        request.subIndex    = subIndex;
        std::memcpy(request.data, data, dataSize);

        transmit(cobId, reinterpret_cast<const SdoFrame*>(&request));

        _state = State::downloadingExpedited;
    }

    // En cas contrari utilitza la transmissio segmentada
    //
    else {
        SdoDownloadInitiateRequest request;
        std::memset(&request, 0, sizeof(request));
        request.withSize    = true;
        request.expedited   = false;
        request.unusedBytes = 0;
        request.index       = index;
        request.subIndex    = subIndex;
        std::memcpy(request.data, &dataSize, sizeof(request.data));

        transmit(cobId, reinterpret_cast<const SdoFrame*>(&request));

        _txContext.toggle = false;
        _state = State::downloadingSegment;
    }

    return StdErrorCode::ok;
}


/// ---------------------------------------------------------------------------
/// @brief    Recepcio de dades des del servidor SDO.
/// @param    cobId: El COBID del servidos SDO.
/// @param    index: Index de la entrada del diccionari.
/// @param    subIndex: Subindex de l'entrada del diccionari.
/// @param    data: Dades a rebre.
/// @return   El resultat de l'operacio.
///
template <typename T_>
requires (sizeof(T_) <= 4) && (std::is_trivially_copyable_v<T_> == true)
StdResult SDOClient::upload(
    CobID cobId,
    UInt16 index,
    UInt8 subIndex,
    T_ &data) {

    if (_state != State::idle)
        return StdErrorCode::busy;

    return StdErrorCode::ok;
}


StdResult SDOClient::upload(
    CobID cobId,
    UInt16 index,
    UInt8 subIndex,
    const UInt8 *data,
    UInt32 dataLength) {

    if (_state != State::idle)
        return StdErrorCode::busy;

    return StdErrorCode::ok;
}


/// ---------------------------------------------------------------------------
/// @brief    Aborta la transmissio.
/// @param    errorCode: Codi d'error SDO.
/// @return   El resultat de l'operacio.
///
StdResult SDOClient::abort(
    SdoError errorCode) {

    if (_state == State::idle)
        return StdErrorCode::errorState;

    SdoAbortRequest request;
    std::memset(&request, 0, sizeof(request));
    request.cs        = SdoCS::abort;
    request.index     = _txContext.index;
    request.subIndex  = _txContext.subIndex;
    request.errorCode = errorCode;

    transmit(_txContext.cobId, reinterpret_cast<const SdoFrame*>(&request));

    _state = State::idle;

    return StdErrorCode::ok;
}




/// ---------------------------------------------------------------------------
/// @brief    Procesa la resposta a 'DownloadExpeditive'
/// @param    request: La trama de la resposta.
/// @return   El resultat de l'operacio.
///
StdResult SDOClient::downloadExpeditedResponse(
    const SdoDownloadInitiateResponse *request) {

    switch (request->scs) {
        case SdoSCS::initiateDownload: {
            _state = State::idle;
            return StdErrorCode::ok;
        }

        case SdoSCS::abort: {
            _state = State::idle;
            return StdErrorCode::error;
        }

        default: {
            _state = State::idle;
            return StdErrorCode::error;
        }
    }
}


/// ---------------------------------------------------------------------------
/// @brief    Procesa la resposta a 'DownloadSegment'
///
StdResult SDOClient::downloadSegmentResponse(
    const SdoDownloadSegmentResponse *response) {

    UInt32 dataSize = _txContext.ptrEnd - _txContext.ptr;
    if (dataSize > 0) {

        UInt8 request[8];
        request[0] =
            SDO0::CCS_DNSEG |
            (_txContext.toggle ? SDO0::T_ONE : SDO0::T_ZERO);

        request[1] = _txContext.ptr != _txContext.ptrEnd ? *_txContext.ptr++ : 0;
        request[2] = _txContext.ptr != _txContext.ptrEnd ? *_txContext.ptr++ : 0;
        request[3] = _txContext.ptr != _txContext.ptrEnd ? *_txContext.ptr++ : 0;
        request[4] = _txContext.ptr != _txContext.ptrEnd ? *_txContext.ptr++ : 0;
        request[5] = _txContext.ptr != _txContext.ptrEnd ? *_txContext.ptr++ : 0;
        request[6] = _txContext.ptr != _txContext.ptrEnd ? *_txContext.ptr++ : 0;
        request[7] = _txContext.ptr != _txContext.ptrEnd ? *_txContext.ptr++ : 0;

        _txContext.toggle = !_txContext.toggle;

        transmit(_txContext.cobId, reinterpret_cast<const SdoFrame*>(&request));

        if (dataSize < 8)
            _state = State::idle;
    }

    return StdErrorCode::error;
}


/*void SDOClient::uploadExpeditedResponse() {

    _state = State::idle;
}



void SDOClient::uploadSegmentResponse() {

}
*/


/// ---------------------------------------------------------------------------
/// @brief    Transmet una trama SDO.
/// @param    cobId: El COBID.
/// @param    frame: Les trama a transmetre.
///
void SDOClient::transmit(
    CobID cobId,
    const SdoFrame* frame) {

    transmitFrame(
        cobId,
        reinterpret_cast<const UInt8*>(frame),
        sizeof(SdoFrame));
}
