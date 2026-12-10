export module Eos.Events;

import Eos.Callbacks;
import Eos.Concepts;


export namespace eos {

    struct NullEventArgs {
	};

	template <typename Sender_, typename Args_>
	class EventRaiser final {
		public:
			using IEvent = ICallbackP2<Sender_*, Args_*>;
			template <typename Instance_> using Event = CallbackP2<Instance_, Sender_*, Args_*>;

		private:
			IEvent *_event;

		public:
			inline EventRaiser() :
				_event {nullptr} {
			}

			inline EventRaiser(IEvent &event) :
				_event {&event} {
			}

			inline void set(IEvent &event) {
				_event = &event;
			}

			inline void set(IEvent &event, bool enabled) {
				_event = &event;
			}

			inline void enable() {

			}

			inline void disable() {
				_event = nullptr;
			}

			inline void raise(Sender_ *sender, Args_ *args) const {
				if (isEnabled())
					_event->execute(sender, args);
			}

			[[nodiscard]] inline bool isEnabled() const {
				return _event != nullptr;
			}

			inline operator bool const () {
				return isEnabled();
			}

			inline void operator () (Sender_ *sender, Args_ *args) {
				raise(sender, args);
			}
	};
}


using namespace eos;
