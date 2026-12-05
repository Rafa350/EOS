export module Eos.System.Collections.IntrusiveForwardList;

import Eos.Concepts;


export namespace eos {

    template <IsClass T_, unsigned tag_>
    class IntrusiveForwardList;

    template <IsClass T_, unsigned tag_>
    class IntrusiveForwardListIterator;

    template <IsClass T_, unsigned tag_>
    class IntrusiveForwardListItem {
        public:
            using ValueType = T_;
            using ValuePtr = ValueType*;

        private:
            ValuePtr _next;

        public:
            IntrusiveForwardListItem() :
                _next {nullptr} {
            }

        friend IntrusiveForwardList<T_, tag_>;
        friend IntrusiveForwardListIterator<T_, tag_>;
    };


    template <IsClass T_, unsigned tag_>
    class IntrusiveForwardListIterator final {
        public:
            using ValueType = T_;
            using ValuePtr = ValueType*;
            using ValueRef = ValueType&;

        private:
            ValuePtr _item;

        public:
            IntrusiveForwardListIterator(ValuePtr item) :
                _item {item} {
            }

            IntrusiveForwardListIterator& operator ++ () {
                _item = _item->_next;
                return *this;
            }

            IntrusiveForwardListIterator operator ++ (int) {
                IntrusiveForwardListIterator iterator(_item);
                _item = _item->_next;
                return iterator;
            }

            ValuePtr operator *() const {
                return _item;
            }

        friend bool operator == (const IntrusiveForwardListIterator &a, const IntrusiveForwardListIterator &b) {
                return a._item == b._item;
        }

        friend bool operator != (const IntrusiveForwardListIterator &a, const IntrusiveForwardListIterator &b) {
            return a._item != b._item;
        }
    };


    template <IsClass T_, unsigned tag_>
    class IntrusiveForwardList final {
        public:
            using ValueType = T_;
            using ValuePtr = ValueType*;
            using Iterator = IntrusiveForwardListIterator<T_, tag_>;
            using CIterator = const IntrusiveForwardListIterator<T_, tag_>;

        private:
            ValuePtr _first;

        public:
            IntrusiveForwardList();
            IntrusiveForwardList(const IntrusiveForwardList &other) = delete;

            IntrusiveForwardList& operator = (const IntrusiveForwardList &other) = delete;

            void addFirst(ValuePtr item);
            void addAfter(ValuePtr afterElement, ValuePtr item);

            void clear();
            void removeFirst();
            void remove(ValuePtr item);

            [[nodiscard]] ValuePtr first() const;
            [[nodiscard]] ValuePtr next(ValuePtr item) const;

            [[nodiscard]] bool isEmpty() const;

            bool contains(ValuePtr item) const {
                auto n = _first;
                while (n != nullptr) {
                    if (n == item)
                        return true;
                    n = n->_next;
                }
                return false;
            }

            Iterator begin() {
                return Iterator(_first);
            }

            CIterator begin() const {
                return CIterator(_first);
            }

            constexpr Iterator end() {
                return Iterator(nullptr);
            }

            constexpr CIterator end() const {
                return CIterator(nullptr);
            }
    };
}


using namespace eos;


/// ---------------------------------------------------------------------------
/// @brief    Constructor per defecte.
/// @tparam   T_: El tipus de l'item.
/// @tparam   tag_: Etiqueta per diferenciar tipus.
///
template <IsClass T_, unsigned tag_>
IntrusiveForwardList<T_, tag_>::IntrusiveForwardList() :
    _first {nullptr} {
}


/// ---------------------------------------------------------------------------
/// @brief    Buida la llista.
/// @tparam   T_: El tipus de l'item.
/// @tparam   tag_: Etiqueta per diferenciar tipus.
///
template <IsClass T_, unsigned tag_>
void IntrusiveForwardList<T_, tag_>::clear() {

    while (!isEmpty())
        removeFirst();
}


/// ---------------------------------------------------------------------------
/// @brief    Afegeix un item al principi de la llista.
/// @tparam   T_: El tipus de l'item.
/// @tparam   tag_: Etiqueta per diferenciar tipus.
/// @param    item: L'item a afeigir.
///
template <IsClass T_, unsigned tag_>
void IntrusiveForwardList<T_, tag_>::addFirst(
    ValuePtr item) {

    item->_next = _first;
    _first = item;
}


/// ---------------------------------------------------------------------------
/// @brief    Afegeix un item despres de l'item especificat.
/// @tparam   T_: El tipus de l'item.
/// @tparam   tag_: Etiqueta per diferenciar tipus.
/// @param    afterEElement: L'item s'afegirar despres d'aquest.
/// @param    item: L'item a afeigir.
///
template <IsClass T_, unsigned tag_>
void IntrusiveForwardList<T_, tag_>::addAfter(
    ValuePtr afterElement,
    ValuePtr item) {

}


/// ---------------------------------------------------------------------------
/// @brief    Elimina el primer item de la llista.
/// @tparam   T_: El tipus de l'item.
/// @tparam   tag_: Etiqueta per diferenciar tipus.
///
template <IsClass T_, unsigned tag_>
void IntrusiveForwardList<T_, tag_>::removeFirst() {

    if (_first != nullptr) {
        auto item = _first;
        _first = _first->_next;
        item->_next = nullptr;
    }
}


/// ---------------------------------------------------------------------------
/// @brief    Elimina un item de la llista.
/// @tparam   T_: El tipus de l'item.
/// @tparam   tag_: Etiqueta per diferenciar tipus.
/// @param    item: L'item a eliminar.
///
template <IsClass T_, unsigned tag_>
void IntrusiveForwardList<T_, tag_>::remove(
    ValuePtr item) {

    ValuePtr p = nullptr;
    for (auto n = _first; n != nullptr; n = n->_next) {
        if (n == item) {
            if (p == nullptr)
                _first = n->_next;
            else
                p->_next = n->_next;
            n->_next = nullptr;
            return;
        }
        p = n;
    }
}


/// ---------------------------------------------------------------------------
/// @brief    Obte el primer item de la llista.
/// @tparam   T_: El tipus de l'item.
/// @tparam   tag_: Etiqueta per diferenciar tipus.
/// @return   El item posterior.
///
template <IsClass T_, unsigned tag_>
IntrusiveForwardList<T_, tag_>::ValuePtr
        IntrusiveForwardList<T_, tag_>::first() const {

    return _first;
}


/// ---------------------------------------------------------------------------
/// @brief    Obte l'item posterior al especificat.
/// @tparam   T_: El tipus de l'item.
/// @tparam   tag_: Etiqueta per diferenciar tipus.
/// @param    item: L'item
/// @return   El item posterior.
///
template <IsClass T_, unsigned tag_>
IntrusiveForwardList<T_, tag_>::ValuePtr
        IntrusiveForwardList<T_, tag_>::next(
    ValuePtr item) const {

    return static_cast<ValuePtr>(item->_next);
}


/// ---------------------------------------------------------------------------
/// @brief    Comprova si la llista es buida.
/// @tparam   T_: El tipus de l'item.
/// @tparam   tag_: Etiqueta per diferenciar tipus.
/// @return   Trus si la llista es buida.
///
template <IsClass T_, unsigned tag_>
bool IntrusiveForwardList<T_, tag_>::isEmpty() const {

    return _first == nullptr;
}
