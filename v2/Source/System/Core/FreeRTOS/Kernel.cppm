module;

#include "FreeRTOS.h"
#include "task.h"


export module Eos.System.Core.Kernel;

import Eos.Types;


export namespace eos {

	class Kernel final {
		public:
			static constexpr UInt32 tickFrequency = configTICK_RATE_HZ;

		public:
			enum class State {
				stopped,
				running,
				suspended
			};

		private:
			static void tickHandler();

		public:
			static void startScheduler();
			static void stopScheduler();

			static void suspendAll();
			static void resumeAll();

			static UInt32 getTickCount();
			static UInt32 getTickCountISR();

			static State getState();

			static bool isRunning() {
				return  getState() == State::running;
			}
	};
}


using namespace eos;


/// ----------------------------------------------------------------------
/// \brief    Inicia el planificador
///
void Kernel::startScheduler(){

	if (xTaskGetSchedulerState() == taskSCHEDULER_NOT_STARTED)
		vTaskStartScheduler();
}


/// ----------------------------------------------------------------------
/// \brief    Para el planificador
///
void Kernel::stopScheduler() {

	if (xTaskGetSchedulerState() != taskSCHEDULER_NOT_STARTED)
		vTaskEndScheduler();
}


/// ----------------------------------------------------------------------
/// \brief    Obte el nombre de tics desde el inici de l'aplicacio
/// \return   El valor.
///
UInt32 Kernel::getTickCount() {

	return xTaskGetTickCount();
}


/// ----------------------------------------------------------------------
/// \brief    Obte el nombre de tics desde el inici de l'aplicacio
/// \return   El valor.
///
UInt32 Kernel::getTickCountISR() {

	return xTaskGetTickCountFromISR();
}


/// ----------------------------------------------------------------------
/// \brief    Obte l'estat del planificador.
/// \return   L'estat.
///
Kernel::State Kernel::getState() {

	switch (xTaskGetSchedulerState()) {
		case taskSCHEDULER_RUNNING:
			return State::running;

		case taskSCHEDULER_SUSPENDED:
			return State::suspended;

		default:
			return State::stopped;
	}
}
