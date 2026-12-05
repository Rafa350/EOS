export module Eos.System.Collections.IntrusiveBidirectionalList;

import Eos.Concepts;


export namespace eos {

    template <IsClass T_, unsigned tag_>
    class IntrusiveBidirectionalList;

    template <IsClass T_, unsigned tag_>
    class IntrusiveBidirectionalListItem {
        public:
            using ValueType = T_;
            using ValuePtr = ValueType*;

        private:
            ValuePtr _next;
            ValuePtr _prev;

        public:
            IntrusiveBidirectionalListItem() :
                _next {nullptr},
                _prev {nullptr} {
            }

        friend IntrusiveBidirectionalList<T_, tag_>;
    };

    template <IsClass T_, unsigned tag_>
    class IntrusiveBidirectionalList final {
        public:
            using ValueType = T_;
            using ValuePtr = ValueType*;

        private:
            ValuePtr _first;
            ValuePtr _last;

        public:
            IntrusiveBidirectionalList();
            IntrusiveBidirectionalList(const IntrusiveBidirectionalList &other) = delete;

            IntrusiveBidirectionalList& operator = (const IntrusiveBidirectionalList &other) = delete;

            void addFirst(ValuePtr item);
            void addLast(ValuePtr item);
            void addBefore(ValuePtr beforeElement, ValuePtr item);
            void addAfter(ValuePtr afterItem, ValuePtr item);

            void clear();
            void removeFirst();
            void removeLast();
            void remove(ValuePtr item);

            [[nodiscard]] ValuePtr first() const;
            [[nodiscard]] ValuePtr last() const;
            [[nodiscard]] ValuePtr next(ValuePtr item) const;
            [[nodiscard]] ValuePtr prev(ValuePtr item) const;

            [[nodiscard]] bool isEmpty() const;
    };

}


using namespace eos;


/// ---------------------------------------------------------------------------
/// @brief    Constructor per defecte.
/// @tparam   T_: El tipus de l'item.
/// @tparam   tag_: Etiqueta per diferenciar tipus.
///
template <IsClass T_, unsigned tag_>
IntrusiveBidirectionalList<T_, tag_>::IntrusiveBidirectionalList() :
    _first {nullptr},
    _last {nullptr} {

}


/// ---------------------------------------------------------------------------
/// @brief    Buida la llista.
///
template <IsClass T_, unsigned tag_>
void IntrusiveBidirectionalList<T_, tag_>::clear() {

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
void IntrusiveBidirectionalList<T_, tag_>::addFirst(
    ValuePtr item) {

    if (_first == nullptr) {
        item->_prev = nullptr;
        item->_next = nullptr;
    }
    else {
        item->_prev = _first->_prev;
        item->_next = _first;
        _first->_prev = item;
    }
    _first = item;
    if (_last == nullptr)
        _last = _first;
}


/// ---------------------------------------------------------------------------
/// @brief    Afegeix un item al final de la llista.
/// @tparam   T_: El tipus de l'item.
/// @tparam   tag_: Etiqueta per diferenciar tipus.
/// @param    item: L'item a afeigir.
///
template <IsClass T_, unsigned tag_>
void IntrusiveBidirectionalList<T_, tag_>::addLast(
    ValuePtr item) {

}


/// ---------------------------------------------------------------------------
/// @brief    Afegeix un item abans de l'item especificat.
/// @tparam   T_: El tipus de l'item.
/// @tparam   tag_: Etiqueta per diferenciar tipus.
/// @param    beforeElement: L'item s'afegirar abans d'aquest. Si Item.
///           aleshores s'afegeix al principi de la llista.
/// @param    item: L'item a afeigir.
///
template <IsClass T_, unsigned tag_>
void IntrusiveBidirectionalList<T_, tag_>::addBefore(
    ValuePtr beforeItem,
    ValuePtr item) {

    if (beforeItem == item)
        addToBegin(item);
}


/// ---------------------------------------------------------------------------
/// @brief    Afegeix un item despres de l'item especificat.
/// @tparam   T_: El tipus de l'item.
/// @tparam   tag_: Etiqueta per diferenciar tipus.
/// @param    afterEElement: L'item s'afegirar despres d'aquest. Si es null,
///           aleshores s'afegeix al final de la llista.
/// @param    item: L'item a afeigir.
///
template <IsClass T_, unsigned tag_>
void IntrusiveBidirectionalList<T_, tag_>::addAfter(
    ValuePtr afterItem,
    ValuePtr item) {

    if (afterItem == nullptr)
        addToEnd(item);
}


/// ---------------------------------------------------------------------------
/// @brief    Elimina el primer item de la llista.
/// @tparam   T_: El tipus de l'item.
/// @tparam   tag_: Etiqueta per diferenciar tipus.
///
template <IsClass T_, unsigned tag_>
void IntrusiveBidirectionalList<T_, tag_>::removeFirst() {

    if (_first != nullptr)
        remove(_first);
}


/// ---------------------------------------------------------------------------
/// @brief    Elimina l'ultim item de la llista.
/// @tparam   T_: El tipus de l'item.
/// @tparam   tag_: Etiqueta per diferenciar tipus.
///
template <IsClass T_, unsigned tag_>
void IntrusiveBidirectionalList<T_, tag_>::removeLast() {

    if (_last != nullptr)
        remove(_last);
}


/// ---------------------------------------------------------------------------
/// @brief    Elimina un item de la llista.
/// @tparam   T_: El tipus de l'item.
/// @tparam   tag_: Etiqueta per diferenciar tipus.
/// @param    item: L'item a eliminar.
///
template <IsClass T_, unsigned tag_>
void IntrusiveBidirectionalList<T_, tag_>::remove(
    ValuePtr item) {

}


/// ---------------------------------------------------------------------------
/// @brief    Obte el primer item de la llista.
/// @tparam   T_: El tipus de l'item.
/// @tparam   tag_: Etiqueta per diferenciar tipus.
/// @return   El primer item.
///
template <IsClass T_, unsigned tag_>
IntrusiveBidirectionalList<T_, tag_>::ValuePtr
        IntrusiveBidirectionalList<T_, tag_>::first() const {

    return _first;
}


/// ---------------------------------------------------------------------------
/// @brief    Obte l'ultim item de la llista.
/// @tparam   T_: El tipus de l'item.
/// @tparam   tag_: Etiqueta per diferenciar tipus.
/// @return   L'ultim item.
///
template <IsClass T_, unsigned tag_>
IntrusiveBidirectionalList<T_, tag_>::ValuePtr
        IntrusiveBidirectionalList<T_, tag_>::last() const {

    return _last;
}


/// ---------------------------------------------------------------------------
/// @brief    Obte l'item posterior al especificat.
/// @tparam   T_: El tipus de l'item.
/// @tparam   tag_: Etiqueta per diferenciar tipus.
/// @param    item: L'item
/// @return   L'item posterior
///
template <IsClass T_, unsigned tag_>
IntrusiveBidirectionalList<T_, tag_>::ValuePtr
        IntrusiveBidirectionalList<T_, tag_>::next(
    ValuePtr item) const {

    return item == nullptr ? nullptr :  item->_next;
}


/// ---------------------------------------------------------------------------
/// @brief    Obte l'item anterior al especificat.
/// @tparam   T_: El tipus de l'item.
/// @tparam   tag_: Etiqueta per diferenciar tipus.
/// @param    item: L'item
/// @return   L'item anterior.
///
template <IsClass T_, unsigned tag_>
IntrusiveBidirectionalList<T_, tag_>::ValuePtr
        IntrusiveBidirectionalList<T_, tag_>::prev(
    ValuePtr item) const {

    return item == nullptr ? nullptr :  item->_prev;
}


/// ---------------------------------------------------------------------------
/// @brief    Comprova si la llista es buida.
/// @tparam   T_: El tipus de l'item.
/// @tparam   tag_: Etiqueta per diferenciar tipus.
/// @return   Trus si la llista es buida.
///
template <IsClass T_, unsigned tag_>
bool IntrusiveBidirectionalList<T_, tag_>::isEmpty() const {

    return _first == nullptr;
}
