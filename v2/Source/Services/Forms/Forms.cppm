export module Eos.Services.Forms;

export import Eos.Services.Forms.Visual;

import Eos.Callbacks;
import Eos.Controllers.Display;
import Eos.Services.Service;
import Eos.Services.Forms.InputVisual;
import Eos.Services.Forms.PropertyObserver;
import Eos.System.Graphics;
import Eos.System.Graphics.Color;
import Eos.System.Core.Queue;
import Eos.System.Core.Task;
import Eos.System.Core.Ticks;
import Eos.Types;


export namespace eos {

    class Form;

    class FormsService: public Service {
        private:
    		constexpr static const char *_serviceName = "Forms";
    		constexpr static UInt32 _serviceStackDepth = 280;
    		constexpr static Task::Priority _servicePriority = Task::Priority::low;

        private:
            DisplayDriver * const _drvDisplay;
            VisualList  _forms;
            Form *_activeForm;
            FormsMessageQueue _messageQueue;

        protected:
			void onExecute() override;
			void onInitialize(ServiceParams &params) override;

        public:
            FormsService(DisplayDriver *drvDisplay);

            void addForm(Form *form);

            void sendMessage(FormMessage &message);
            bool postMessage(FormMessage &message, Ticks blockTime);

            bool postInitializeMessage(Ticks blockTime);
            bool postKeyboardMessage(KeyboardMessageID id, Ticks blockTime);
            bool postSelectorMessage(SelectorMessageID id, Ticks blockTime);

            void setActiveForm(Form *form);
    };


    class RenderContext {

    };

    class Control: public InputVisual {
        private:
            Color _backgroundColor;
            Color _borderColor;
            Int16 _borderThickness;

        protected:
            void onMessage(FormMessage &message) override;
            void onPropertyChanged(void *property) override;
            void onRender(Graphics *graphics) override;

        public:
            Control(const Point &position, const Size &size);
            Control(const Control &) = delete;
            Control(const Control &&) = delete;

            inline void setBackgroundColor(Color value) { setProperty(_backgroundColor, value); }
            inline void setBorderColor(Color value) { setProperty(_borderColor, value); }
            inline void setBorderThickness(Int16 value) { setProperty(_borderThickness, value); }

            inline Color getBackgroundColor() const { return _backgroundColor; }
            inline Color getBorderColor() const { return _borderColor; }
            inline Int16 getBorderThickness() const { return _borderThickness; }
    };


    class Form: public Visual {
        private:
            using ChildPropertyChangedEvent = PropertyObserver::PropertyChangedEvent<Form>;

        private:
            Control *_activeControl;
            ChildPropertyChangedEvent _childPropertyChangedEvent;
            void *_dataContext;

        private:
            void childPropertyChangedEventHandler(PropertyObserver *sender, PropertyObserver::PropertyChangedEventArgs *args);

        protected:
            virtual void onActivated(Form *deactivatedForm);
            virtual void onDeactivated(Form *activatedForm);
            void onAddChild(Visual *child) override;
            virtual void onChildPropertyChanged(Visual *child, void *property);
            void onMessage(FormMessage &message) override;

        public:
            Form();
            Form(void *dataContext);

            inline void setDataContext(void *value) { setProperty(_dataContext, value); }
            inline void setActiveControl(Control *value) { setProperty(_activeControl, value); }
            inline void *getDataContext() const { return _dataContext; }
    };

}
