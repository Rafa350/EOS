export module Eos.Services.CanOPen.PDOProducer;

export import Eos.Services.CanOpen.Module;

import Eos.Events;
import Eos.Services.CanOpen._Types;
import Eos.Services.CanOpen.Dictionary;
import Eos.Result;
import Eos.Types;


export namespace eos {

    class PDOProducer final: public CanOpenModule {
        private:
            enum class State {
				reset,
                stopped,
                active
            };

		private:
			static constexpr UInt32 maxPdoId = 4;

        private:
            State _state;
            CanOpenDictionary * const _dictionary;

        private:
            bool isEntryMapped(UInt8 tpdoId, UInt32 entryId);
            void transmitPDO(UInt8 tpdoId);
            void transmit(CobID cobId, const UInt8* frame, UInt32 frameSize);

		protected:
            StdResult onActivate() override;
            StdResult onDeactivate() override;

        public:
            PDOProducer(CanOpenDictionary *dictionary);

			bool isActive() const override;

			State getState() const { return _state; }

			StdResult processChange(UInt16 index, UInt8 subIndex);
            StdResult processChange(UInt32 entryId);
            StdResult processSync();
    };
}


using namespace eos;


/// ---------------------------------------------------------------------------
/// @brief    Constructor.
/// @param    dictionary: El diccionari
///
PDOProducer::PDOProducer(
    CanOpenDictionary *dictionary):

    _state {State::reset},
    _dictionary {dictionary} {

	_state = State::stopped;
}


/// ---------------------------------------------------------------------------
/// @brief    Es crida per activa el modul PDOProducer.
/// @return   True si s'ha iniciat correctament.
///
StdResult PDOProducer::onActivate() {

    _state = State::active;

    return StdErrorCode::ok;
}


/// ---------------------------------------------------------------------------
/// @brief    Es crida per desactiva el modul PDOProducer.
/// @return   True si s'ha parat correctament.
///
StdResult PDOProducer::onDeactivate() {

    _state = State::stopped;

    return StdErrorCode::ok;
}


/// ---------------------------------------------------------------------------
/// @brief    Comprova si el modul PDOProducer esta actiu.
/// @return   El resultat de l'operacio.
///
bool PDOProducer::isActive() const {

	return _state == State::active;
}


/// ---------------------------------------------------------------------------
/// @brief    Procesa el canvi en una entrada del diccionari
/// @param    indec: L'index.
/// @param    subIndex: El subindex.
/// @return   El resultat de l'operacio.
///
StdResult PDOProducer::processChange(
	UInt16 index,
	UInt8 subIndex) {

	if (!isActive())
		return StdErrorCode::errorState;

	auto entryId = _dictionary->find(index, subIndex);
	if (entryId == CanOpenDictionary::invalidEntryId)
		return StdErrorCode::errorParameter;

	return processChange(entryId);
}


/// ---------------------------------------------------------------------------
/// @brief    Procesa el canvi en una entrada del diccionari
/// @param    entryId: Identificador de l'entrada.
/// @return   El resultat de l'operacio.
///
StdResult PDOProducer::processChange(
    UInt32 entryId) {

    if (!isActive())
        return StdErrorCode::errorState;

    // Comprova les entrades 0x1800 per si hi ha TPDO asincrones
    //
    for (UInt8 pdoId = 0; pdoId < maxPdoId; pdoId++) {

        // Verifica que la entrada, estigui mapejada en un TPDO
        //
        if (isEntryMapped(pdoId, entryId)) {

            UInt32 flags;
            UInt8 transmissionType;

            if (_dictionary->readU32(0x1800 + pdoId, 0x01, flags) &&
                _dictionary->readU8(0x1800 + pdoId, 0x02, transmissionType)) {

                if ((transmissionType == 254) && ((flags & (1 << 31)) == 0))
                    transmitPDO(pdoId);
            }
        }
    }

    return StdErrorCode::ok;
}


/// ----------------------------------------------------------------------
/// @brief    Procesa un senyal de sincronitzacio
/// @return   El resultat de l'operacio.
///
StdResult PDOProducer::processSync() {

    if (!isActive())
        return StdErrorCode::errorState;

    // Comprova les entrades 0x1800 per si hi han TPDOs sincrons
    // per enviar
    //
    for (UInt8 pdoId = 0; pdoId < maxPdoId; pdoId++) {

        UInt32 flags;
        UInt8 transmissionType;

        if (_dictionary->readU32(0x1800 + pdoId, 0x01, flags) &&
            _dictionary->readU8(0x1800 + pdoId, 0x02, transmissionType)) {

            if ((transmissionType <= 240) && ((flags & (1 << 31)) == 0))
                transmitPDO(pdoId);
        }
    }

    return StdErrorCode::ok;
}


/// ----------------------------------------------------------------------
/// @brief    Comprova si una entrada esta mapejada en un PDO.
/// @param    pdoId: El PDO.
/// @param    entryId: El identificador de l'entrada.
/// @return   True si esta mapejada.
///
bool PDOProducer::isEntryMapped(
	UInt8 pdoId,
	UInt32 entryId) {

	UInt8 numMaps;
	if (_dictionary->readU8(0x1A00 + pdoId, 0, numMaps)) {
		for (auto i = 0; i < numMaps; i++) {

			UInt32 map;
			if (_dictionary->readU32(0x1A00 + pdoId, i + 1, map)) {

				UInt16 mapIndex = (map >> 16) & 0xFFFF;
				UInt8 mapSubIndex = (map >> 8) & 0xFF;
				if (entryId == _dictionary->find(mapIndex, mapSubIndex))
					return true;
			}
		}
	}

	return false;
}


/// ---------------------------------------------------------------------------
/// @brief    Transmet un PDO.
/// @param    tpdoId: Identificador del PDO.
///
void PDOProducer::transmitPDO(
    UInt8 tpdoId) {

	UInt8 maxCount;
	if (_dictionary->readU8(0x1A00 + tpdoId, 0x00, maxCount) && maxCount > 0) {

		UInt8 frame[8];
		UInt8 *pData = frame;
		UInt8 dataLen = 0;

		// Mapeja els elements un a un
		//
		bool ok = true;
		for (auto count = 0; (count < maxCount) && ok; count++) {

			UInt32 mapInfo;
			ok = _dictionary->readU32(0x1A00 + tpdoId, count + 1, mapInfo);
			if (ok) {

				UInt16 mapIndex = (mapInfo >> 16) & 0xFFFF;
				UInt8 mapSubIndex = (mapInfo >> 8) & 0xFF;
				unsigned mapLength = (mapInfo & 0xFF) / 8;

				auto entryId = _dictionary->find(mapIndex, mapSubIndex);
				ok = entryId != CanOpenDictionary::invalidEntryId;
				if (ok) {
					switch (mapLength) {
						case sizeof(UInt8):
							ok = (dataLen + sizeof(UInt8)) < sizeof(frame);
							if (ok) {
								UInt8 value;
								ok = _dictionary->readU8(entryId, value);
								if (ok) {
									*(pData++) = value;
									dataLen += sizeof(UInt8);
								}
							}
							break;

						case sizeof(UInt16):
							ok = (dataLen + sizeof(UInt16)) < sizeof(frame);
							if (ok) {
								UInt16 value;
								ok = _dictionary->readU16(entryId, value);
								if (ok) {
									*(pData++) = value & 0xFF;
									*(pData++) = (value >> 8) & 0xFF;
									dataLen += sizeof(UInt16);
								}
							}
							break;

						case sizeof(UInt32):
							ok = (dataLen + sizeof(UInt32)) < sizeof(frame);
							if (ok) {
								UInt32 value;
								ok = _dictionary->readU32(entryId, value);
								if (ok) {
									*(pData++) = value & 0xFF;
									*(pData++) = (value >> 8) & 0xFF;
									*(pData++) = (value >> 16) & 0xFF;
									*(pData++) = (value >> 24) & 0xFF;
									dataLen += sizeof(UInt32);
								}
							}
							break;

						default:
							ok = false;
							break;
					}
				}
			}
		}

		if (ok) {
			UInt32 cobid;
			if (_dictionary->readU32(0x1800 + tpdoId, 0x01, cobid))
				transmit(CobID::make(cobid), frame, dataLen);
		}
	}
}


/// ---------------------------------------------------------------------------
/// @brief    Transmet una trama PDO.
/// @param    cobId: El COBID.
/// @param    frame: Les trama a transmetre.
/// @param    frameSize: El tasmanyd e la trama
///
void PDOProducer::transmit(
    CobID cobId,
    const UInt8* frame,
	UInt32 frameSize) {

	transmitFrame(cobId, frame, frameSize);
}
