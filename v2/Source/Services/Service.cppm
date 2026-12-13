export module Eos.Services.Service;

import Eos.Types;
import Eos.System.Application;
import Eos.System.Core.Task;


export namespace eos {

    class Service: private NonCopyableClass {
    	public:
			enum class State {
				stop,
				run
			};

    	protected:
			struct ServiceParams {
				const char *name;
				Task::Priority priority;
				UInt32 stackDepth;
			};

    	private:
			static constexpr const char *_defaultName = "Service";
			static constexpr unsigned _defaultStackDepth = 256;
			static constexpr Task::Priority _defaultPriority = Task::Priority::normal;

    	private:
    		Task::Event<Service> _taskEvent;
    		Task *_task;
    		State _state;
    		volatile bool _stopSignal;

    	private:
    		void taskEventHandler(Task *task, Task::EventArgs *args);

        protected:
            Service();

            virtual void onStart();
            virtual void onStarted();
            virtual void onStop();
            virtual void onStopped();
            virtual void onExecute() = 0;
            virtual void onInitialize(ServiceParams &params);

            bool stopSignal() const;

        public:
            virtual ~Service();

            void start();
            void stop();

            Task * getTask() const { return _task; }
            State getState() const { return _state; }
    };

}


using namespace eos;


/// ----------------------------------------------------------------------
/// \brief    Constructor.
///
Service::Service():
	_taskEvent {*this, &Service::taskEventHandler},
	_task {nullptr},
	_state {State::stop},
	_stopSignal {false} {
}


/// ----------------------------------------------------------------------
/// \brief    Destructor.
///
Service::~Service() {

	if (_task != nullptr)
		delete _task;
}


/// ----------------------------------------------------------------------
/// \brief    Inicia l'execucio del servei.
///
void Service::start() {

	if (_state == State::stop) {

		ServiceParams params = {
			.name = _defaultName,
			.priority = _defaultPriority,
			.stackDepth = _defaultStackDepth
		};

		onInitialize(params);

		onStart();
		_task = new Task(
			params.stackDepth,
			params.priority,
			params.name,
			_taskEvent);

		_state = State::run; //******** Aqui?
	}
}


/// ----------------------------------------------------------------------
/// \brief    Atura l'execucio del servei.
///
void Service::stop() {

	if (_state == State::run) {
		onStop();
		_stopSignal = true;
	}
}


/// ----------------------------------------------------------------------
/// \brief    Comprova si cal aturar el servei.
/// \return   True en cas afirmatiu.
///
bool Service::stopSignal() const {

	return _stopSignal;
}


/// ----------------------------------------------------------------------
/// \brief    Handler de la tasca.
/// \params   args: Parametres.
///
void Service::taskEventHandler(
	Task *task,
	Task::EventArgs *args) {

	_state = State::run; //********* O aqui?
	onStarted();
	onExecute();
	_state = State::stop;
	onStopped();
}


/// ----------------------------------------------------------------------
/// \brief    Es crida per inicialitza els parametres del servei.
/// \param    params: Els parametres del servei.
///
void Service::onInitialize(
	ServiceParams &paramms) {

}


/// ----------------------------------------------------------------------
/// \brief    Es crida al inici del servei.
///
void Service::onStart() {

}


/// ----------------------------------------------------------------------
/// \brief    Es crida un cop iniciat el servei.
///
void Service::onStarted() {

}


/// ----------------------------------------------------------------------
/// \brief    Es crida al aturar el servei.
///
void Service::onStop() {

}


/// ----------------------------------------------------------------------
/// \brief    Es crida un cop aturar el servei.
///
void Service::onStopped() {

}
