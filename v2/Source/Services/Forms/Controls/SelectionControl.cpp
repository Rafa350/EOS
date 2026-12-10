export module Eos.Services.Forms.Controls.Selection;

import Eos.Services.Forms;
import Eos.System.Graphics;
import Eos.Types;


export namespace eos {

	class SelectionControl: public Control {
		private:
			const char **_values;
			UInt32 _numValues;
			UInt32 _index;

		protected:
            void onMessage(FormMessage &message) override;
            void onRender(Graphics *graphics) override;

		public:
            SelectionControl(const Point &position, const Size &size);

            inline void setValues(const char **values, UInt32 numValues) {
            	_numValues = numValues;
            	setProperty(_values, values);
            }
            inline UInt32 getIndex() const {
            	return _index;
            }
            inline const char* getValue() const {
            	return _index < 0 ? nullptr : _values[_index];
            }
	};
}


using namespace eos;


SelectionControl::SelectionControl(
	const Point &position,
	const Size &size):

	Control {position, size},
	_values {nullptr},
	_numValues {0},
	_index {(UInt32)-1} {


}
