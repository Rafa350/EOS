export module Eos.System.Collections.IntrusiveRing;

import Eos.Concepts;
import Eos.System.Collections.IntrusiveBidirectionalList;
import Eos.Types;


export namespace eos {

    template <IsClass T_, unsigned tag_>
    class IntrusiveRing: protected NonCopyableClass {
        private:
            using ValueType = T_;
            using ValuePtr = ValueType*;
            using List = IntrusiveBidirectionalList<T_, 0>;

        private:
            List _list;

        public:
            void add(ValuePtr item) {
                _list.addFirst(item);
            }

            ValuePtr remove() {
                auto item = _list.getBack();
                 _list.removeLast();
                 return item;
            }

            bool isEmpty() const {
                return _list.isEmpty();
            }

            bool isFull() const {
                return _list.isFull();
            }
    };

}
