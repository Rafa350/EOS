export module Eos.System.Collections.Lifo;

import Eos.Math;
import Eos.Types;


export namespace eos {

	/// @brief Implementa un contenidor FIFO.
	/// \remarks El contenidor enmagatzema copies del item en un buffer extern.
	///
	template <typename T_>
	class Lifo: public NonCopyableClass {
		public:
			using ValueType = T_;
			using ValuePtr = ValueType*;
			using ValueCPtr = const ValueType*;
			using ValueRef = ValueType&;
			using ValueCRef = const ValueType&;

		private:
			ValuePtr const _container;
			UInt32 const _capacity;
			UInt32 _sp;
			static constexpr UInt32 _spEmpty = Math::maxU32;

		public:

			/// @brief Constructor per defecte
			/// @param container: El contenidor de dades.
			/// @param capacity: La capacitat del contenidor.
			///
			Lifo(ValuePtr container, UInt32 capacity):
				_container {container},
				_capacity {capacity},
				_sp {_spEmpty} {
			}

			/// @brief Afegeix un item a la pila.
			/// @param item: L'item a afeigir.
			//
			void push(ValueCRef item) {
				if (_sp != _capacity)
					_container[++_sp] = item;
			}

			/// @brief Elimina un item de la pila.
			///
			void pop() {
				if (_sp != _spEmpty)
					_sp--;
			}

			/// @brief: Obte un item de la pila.
			/// @return: El item
			///
			ValueRef peek() {
				return _container[_sp];
			}

			/// @brief: Obte un item de la pila.
			/// @return: El item.
			///
			ValueCRef peek() const {
				return _container[_sp];
			}

			/// @brief Buida la pila.
			///
			void clear() {
				_sp = _spEmpty;
			}

			/// @brief: Indica si la pila es buida.
			/// @return: True si es buida.
			///
			bool isEmpty() const {
				return _sp == _spEmpty;
			}

			/// @brief: Indica si la pila es plena
			/// @return: True si es plena.
			///
			bool isFull() const {
				return _sp == _capacity - 1;
			}

			/// @brief Obte el tamany de la pila.
			/// \return El valor.
			///
			UInt32 getCount() const {
				return _sp + 1;
			}

			/// @brief Obte capacitat actual de la pila.
			/// \return El valor.
			///
			UInt32 getCapacity() const {
				return _capacity;
			}
	};


	template <typename T_, UInt32 capacity_>
	class FixedCapacityLifo: public Lifo<T_> {
		private:
			T_ _container[capacity_];

		public:
			FixedCapacityLifo() :
				Lifo<T_>(_container, capacity_) {
				}
	};

}
