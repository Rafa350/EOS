export module Eos.System.Collections.CircularBuffer;

import Eos.Concepts;
import Eos.Types;


export namespace eos {

    template <typename T_>
    class Ring: public NonCopyableClass {
        public:
            using ValueType = T_;
            using ValuePtr = ValueType*;
            using ValueRef = ValueType&;
            using ValueCRef = const ValueType&;

        private:
            ValuePtr const _container;
            UInt32 const _capacity;
            UInt32 _count;
            UInt32 _getIdx;
            UInt32 _putIdx;

        public:
            Ring(ValuePtr container, UInt32 capacity):
                _container {container},
                _capacity {capacity},
                _count {0},
                _putIdx {0},
                _getIdx {0} {
            }

            bool add(ValueCRef value) {
                if (_count < _capacity) {
                    _container[_putIdx] = value;
                    _putIdx++;
                    if (_putIdx == _capacity)
                        _putIdx = 0;
                    _count++;
                    return true;
                }
                return false;
            }

            bool remove(ValueRef value) {
                if (_count > 0) {
                    value = _container[_getIdx];
                    _getIdx++;
                    if (_getIdx == _capacity)
                        _getIdx = 0;
                    _count--;
                    return true;
                }
                return false;
            }

            void clear() {
                _count = 0;
                _getIdx = 0;
                _putIdx = 0;
            }

            UInt32 getCount() const {
                return _count;
            }

            UInt32 getCapacity() const {
                return _capacity;
            }

            bool isEmpty() const {
                return _count == 0;
            }

            bool isFull() const {
                return _count == _capacity;
            }
    };
}
