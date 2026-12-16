module;

#include "FreeRTOS.h"


export module Eos.System.Core.HeapAllocator;

import Eos.Types;
import Eos.Math;


export namespace eos {

    class HeapAllocator: private StaticClass<HeapAllocator> {
        private:
            static UInt32 _allocateCount;
            static UInt32 _deallocateCount;
#ifdef EOS_DEBUG
            static UInt32 _minSize;
            static UInt32 _maxSize;
            static UInt32 _count8Bytes;
            static UInt32 _count16Bytes;
            static UInt32 _count32Bytes;
            static UInt32 _count48Bytes;
            static UInt32 _count64Bytes;
#endif

        public:
            [[nodiscard]] static void * allocate(UInt32 size);
            static bool deallocate(void *ptr);

			static UInt32 getAllocateCount() {
				return _allocateCount;
			}

			static UInt32 getDeallocateCount() {
				return _deallocateCount;
			}

            static void *getStoragePtr();
            static UInt32 getStorageSize();
            static UInt32 getAvailableSize();
            static UInt32 getAllocatedSize();
    };

    UInt32 HeapAllocator::_allocateCount = 0;
    UInt32 HeapAllocator::_deallocateCount = 0;
#ifdef EOS_DEBUG
    UInt32 HeapAllocator::_minSize = Math::maxU32;
    UInt32 HeapAllocator::_maxSize = Math::minU32;
    UInt32 HeapAllocator::_count8Bytes = 0;
    UInt32 HeapAllocator::_count16Bytes = 0;
    UInt32 HeapAllocator::_count32Bytes = 0;
    UInt32 HeapAllocator::_count48Bytes = 0;
    UInt32 HeapAllocator::_count64Bytes = 0;
#endif
}


#if (configAPPLICATION_ALLOCATED_HEAP == 1)
extern "C" {
    export uint8_t ucHeap[configTOTAL_HEAP_SIZE];
}
#endif


using namespace eos;


/// ---------------------------------------------------------------------------
/// \brief    Obte un bloc de memoria
/// \param    size: Tamany del bloc de momoria.
/// \return   Punter al bloc de memoria. nullptr en cas d'error.
///
void* HeapAllocator::allocate(
    UInt32 size) {

	void *ptr = pvPortMalloc(size);
	if (ptr != nullptr)
		_allocateCount++;

#ifdef EOS_DEBUG
	_minSize = eos::Math::min(_minSize, size);
	_maxSize = eos::Math::max(_maxSize, size);

    if (size <= 8)
        _count8Bytes++;
    else if (size <= 16)
        _count16Bytes++;
    else if (size <= 32)
        _count32Bytes++;
    else if (size <= 48)
        _count48Bytes++;
    else if (size <= 64)
        _count64Bytes++;
#endif

    return ptr;
}


/// ---------------------------------------------------------------------------
/// \brief    Allibera un bloc de memoria.
/// \param    p: Punter al bloc de memoria.
///
bool HeapAllocator::deallocate(
    void *ptr) {

	if (ptr != nullptr) {
		_deallocateCount++;
		vPortFree(ptr);
	}

    return true;
}


/// ---------------------------------------------------------------------------
/// \brief    Obte l'adressa del magatzem
/// \return   L'adressa.
///
void * HeapAllocator::getStoragePtr() {

	return ucHeap;
}


/// ---------------------------------------------------------------------------
/// \brief    Obte el nombre de bytes del magetzem.
/// ºreturn   El valor.
///
UInt32 HeapAllocator::getStorageSize() {

	return configTOTAL_HEAP_SIZE;
}


/// ---------------------------------------------------------------------------
/// \brief    Obte el nombre de bytes disponibles en el heap
/// \return   El valor.
///
UInt32 HeapAllocator::getAvailableSize() {

	return xPortGetFreeHeapSize();
}


/// ---------------------------------------------------------------------------
/// \brief    Obte el nombre de bytes utilitzats en el heap
/// \return   El valor.
///
UInt32 HeapAllocator::getAllocatedSize() {

	return configTOTAL_HEAP_SIZE - xPortGetFreeHeapSize();
}
