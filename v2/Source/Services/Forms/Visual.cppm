export module Eos.Services.Forms.Visual;

import Eos.Services.Forms.PropertyObserver;
import Eos.System.Collections.IntrusiveForwardList;
import Eos.System.Core.Queue;
import Eos.System.Graphics.Canvas;
import Eos.System.Graphics.Point;
import Eos.System.Graphics.Rect;
import Eos.System.Graphics.Size;
import Eos.Types;


export namespace eos {

	class Visual;

    enum class FormMessageID {
    	selector,
		keyboard,
		pointer,
		activated,
		deactivated,
		initialize
    };

    enum class SelectorMessageID {
    	inc,
		dec,
		press,
		release
    };

    enum class KeyboardMessageID {
    	up,
		down,
		enter,
    };

    struct FormSelectorMessage {
    	SelectorMessageID id;
    };

    struct FormKeyboardMessage {
    	KeyboardMessageID id;
    };

	struct FormPointerMessage {

	};

	struct ActivatedMessage {
		Visual *deactivatedForm;
	};

	struct DeactivatedMessage {
		Visual *activatedForm;
	};

    struct FormMessage {
    	FormMessageID id;
        Visual *target;
    	union {
    		FormSelectorMessage selector;
			FormPointerMessage pointer;
    		FormKeyboardMessage keyboard;
			ActivatedMessage activated;
			DeactivatedMessage deactivated;
    	};
    };
	using FormsMessageQueue = Queue<FormMessage>;


	using VisualList = IntrusiveForwardList<Visual, 0>;
    using VisualListItem = IntrusiveForwardListItem<Visual, 0>;

    class Visual: public VisualListItem, public PropertyObserver, public NonCopyableClass {
    	private:
    		Point _position;
    		Size _size;
    		Visual *_parent;
    		VisualList _childs;
            bool _renderPending;

    	protected:
            virtual void onAddChild(Visual *child);
            virtual void onMessage(FormMessage &message);
            virtual void onRender(Graphics *graphics);
            virtual void onPropertyChanged(void *property);

    	public:
            Visual(const Point &position, const Size &size);

            inline void setPosition(const Point &value) { setProperty(_position, value); }
            inline void setSize(const Size &value) { setProperty(_size, value); }

            inline Visual* getParent() const { return _parent; }
            Visual *getRoot();
            inline const Point& getPosition() const { return _position; }
            inline const Size& getSize() const { return _size; }

            bool isRenderPending() const;

    		void addChild(Visual *visual);

            void invalidate();
            void message(FormMessage &message);
    		void render(Graphics *graphics);
    };
}


using namespace eos;


/// ---------------------------------------------------------------------------
/// @brief    Constructor.
/// @param    position: La posicio del visual relativa al seu pare.
/// @param    size: El tamany del visual.
///
Visual::Visual(
	const Point &position,
	const Size &size):

	_position {position},
	_size {size},
	_parent {nullptr},
	_renderPending {true} {

}


/// ---------------------------------------------------------------------------
/// @brief    Afegeix un visual a la llista de fills.
/// @param    child: El visual a afeigit.
///
void Visual::addChild(
	Visual *child) {

	if (child->_parent == nullptr) {
		child->_parent = this;
		_childs.addFirst(child);
		onAddChild(child);
	}
}


/// ---------------------------------------------------------------------------
/// @brief    Retorna l'arrel de l'arbre de visuals.
/// @return   El visual root
///
Visual *Visual::getRoot() {

	Visual *root = this;

	while (root->_parent != nullptr)
		root = root->_parent;

	return root;
}


/// ---------------------------------------------------------------------------
/// @brief    Es crida per procesar un missatge
/// @param    message: El missatge.
///
void Visual::onMessage(
	FormMessage &message) {

    // -----------------
    // Accio per defecte
    // -----------------
}


/// ---------------------------------------------------------------------------
/// @brief    Es crida per renderitzar el visual.
/// @param    graphic: L'objecte grafic per dibuixar.
///
void Visual::onRender(
	Graphics *graphics) {

    // -----------------
    // Accio per defecte
    // -----------------
}


/// ---------------------------------------------------------------------------
/// @brief    Es crida quant canvia de valor d'una propietat.
/// @param    property: La propietat.
///
void Visual::onPropertyChanged(
	void *property) {

	if ((property == &_position) ||
	    (property == &_size))
		invalidate();

	PropertyObserver::onPropertyChanged(property);
}


/// ---------------------------------------------------------------------------
/// @brief    Es crida quant s'afegeix un fill.
/// @param    child: el fill.
///
void Visual::onAddChild(
	Visual *child) {

}


/// ---------------------------------------------------------------------------
/// @brief    Renderitza el visual i els seus fills.
/// @param    graphics: Objecte grafic per dibuixar.
///
void Visual::render(
	Graphics *graphics) {

	onRender(graphics);

	for (auto child: _childs)
		child->render(graphics);

	_renderPending = false;
}


/// ---------------------------------------------------------------------------
/// @brief    Invalida el visual i  força el renderitzat.
///
void Visual::invalidate() {

	_renderPending = true;
}


/// ---------------------------------------------------------------------------
/// @brief    Procesa un missatge.
/// @param    message: El missatge.
///
void Visual::message(
	FormMessage &message) {

	onMessage(message);

	//if (_parent)
	//	_parent->onMessage(message);
}


/// ---------------------------------------------------------------------------
/// @brief    Comprova si el visual esta pendent de renderitzar.
/// @return  Trie si esta pendent.
///
bool Visual::isRenderPending() const {

	for (auto child: _childs)
		if (child->isRenderPending())
			return true;

	return _renderPending;
}
