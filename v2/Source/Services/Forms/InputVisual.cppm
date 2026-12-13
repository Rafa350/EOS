export module Eos.Services.Forms.InputVisual;

import Eos.Services.Forms.Visual;
import Eos.System.Graphics.Point;
import Eos.System.Graphics.Size;
import Eos.Types;


export namespace eos {

    enum class InputDevice {
        keyboard,
        selector,
        pointer
    };

    enum class KeyAction {
        press,
        release,
        repeat
    };

    enum class KeyType {
        up,
        down,
        left,
        right,
        enter,
        escape,
        character
    };

    struct KeyboardContext{
        KeyAction action;
        KeyType type;
        UInt8 code;
    };


    enum class SelectorAction {
        press,
        release,
        rotateLeft,
        rotateRight
    };

    struct SelectorContext {
        SelectorAction action;
        Int32 delta;
    };


    enum class PointerAction {
        press,
        release,
        move
    };

    struct PointerContext {
        PointerAction action;
        Point position;
    };


    class InputVisual: public Visual {
        private:
            void processKeyboardMessage(FormKeyboardMessage *message);
            void processPointerMessage(FormPointerMessage *message);
            void processSelectorMessage(FormSelectorMessage *message);

        protected:
            void onMessage(FormMessage &message) override;
            virtual void onKeyboard(KeyboardContext *context);
            virtual void onPointer(PointerContext *context);
            virtual void onSelector(SelectorContext *context);

        public:
            InputVisual(const Point &position, const Size &size);

    };
}


using namespace eos;


/// ---------------------------------------------------------------------------
/// @brief    Constructor.
/// @param    position: La posicio del visual relativa al seu pare.
/// @param    size: El tamany del visual.
///
InputVisual::InputVisual(
	const Point &position,
	const Size &size):

	Visual {position, size} {

}


/// ---------------------------------------------------------------------------
/// @brief    Es crida quant arriba un missatge.
/// @param    message: El missatge.
///
void InputVisual::onMessage(
    FormMessage &message) {

    switch (message.id) {
        case FormMessageID::keyboard:
            processKeyboardMessage(&message.keyboard);
            break;

        case FormMessageID::selector:
            processSelectorMessage(&message.selector);
            break;

        case FormMessageID::pointer:
            processPointerMessage(&message.pointer);
            break;

        default:
            Visual::onMessage(message);
            break;
    }
}


/// ---------------------------------------------------------------------------
/// @brief    Procesa el missatge del teclat.
/// @param    message: El missatge.
///
void InputVisual::processKeyboardMessage(
    FormKeyboardMessage *message) {

    KeyboardContext context;

    switch (message->id) {
        case KeyboardMessageID::up:
            context.type = KeyType::up;
            break;

        case KeyboardMessageID::down:
            context.type = KeyType::down;
            break;

        case KeyboardMessageID::enter:
            context.type = KeyType::enter;
            break;

        default:
            return;
    }

    context.action = KeyAction::press;
    context.code = 0;

    onKeyboard(&context);
}


/// ---------------------------------------------------------------------------
/// @brief    Procesa el missatge del punter.
/// @param    message: El missatge.
///
void InputVisual::processPointerMessage(
    FormPointerMessage *message) {

    PointerContext context;

    onPointer(&context);
}


/// ---------------------------------------------------------------------------
/// @brief    Procesa el missatge del selector.
/// @param    message: El missatge.
///
void InputVisual::processSelectorMessage(
    FormSelectorMessage *message) {

    SelectorContext context;

    onSelector(&context);
}


/// ---------------------------------------------------------------------------
/// @brief    Es crida al rebre una entrada del teclat.
/// @param    context: El context del teclat.
///
void InputVisual::onKeyboard(
    KeyboardContext *context) {

    // -----------------
    // Accio per defecte
    // -----------------
}


/// ---------------------------------------------------------------------------
/// @brief    Es crida al rebre una entrada del selector.
/// @param    context: El context del selector.
///
void InputVisual::onSelector(
    SelectorContext *context) {

    // -----------------
    // Accio per defecte
    // -----------------
}


/// ---------------------------------------------------------------------------
/// @brief    Es crida al rebre una entrada del punter.
/// @param    context: El context del punter.
///
void InputVisual::onPointer(
    PointerContext *context) {

    // -----------------
    // Accio per defecte
    // -----------------
}
