export module Eos.System.Graphics.Pen;

import Eos.System.Graphics.Color;
import Eos.System.Graphics.ColorDefinitions;
import Eos.Types;


export namespace eos {

	class Pen final {
		public:
			enum class Style {
				null,
				solid
			};

			enum class CapStyle {

			};

			enum class JoinStyle {

			};

		private:
			Style _style;
			Color _color;
			UInt16 _thickness;

		public:
			Pen();
			Pen(Color color, UInt16 thickness);
			Pen(const Pen &pen);

			Pen& operator = (const Pen &pen);
			bool operator == (const Pen &pen) const;
			inline bool operator != (const Pen &pen) const { return !(*this == pen); }

			inline Color getColor() const { return _color; }
			inline UInt16 getThickness() const { return _thickness; }
			inline Style getStyle() const { return _style; }

			inline bool isNull() const { return _style == Style::null; }
	};
}


using namespace eos;


/// ---------------------------------------------------------------------------
/// @brief    Constructor.
///
Pen::Pen() :

	_style(Style::null),
	_color(Colors::transparent),
	_thickness(0) {

}


/// ---------------------------------------------------------------------------
/// @brief    Constructor.
/// @param    color: El color de linia.
/// @param    thickness: Amplada de linia.
///
Pen::Pen(
	Color color,
	UInt16 thickness):

	_style(Style::solid),
	_color(color),
	_thickness(thickness) {

}


/// ---------------------------------------------------------------------------
/// @brief    Constructor de copia.
/// @param    pen: L'objecte a copiar.
///
Pen::Pen(
	const Pen &pen):

	_style(pen._style),
	_color(pen._color),
	_thickness(pen._thickness) {

}


/// ---------------------------------------------------------------------------
/// @brief    Operador d'asignacio.
/// @param    pen L'objecte a asignar.
/// \return   El propi objecte.
///
Pen& eos::Pen::operator = (
	const Pen &pen) {

	_style = pen._style;
	_color = pen._color;
	_thickness = pen._thickness;

	return *this;
}


/// ---------------------------------------------------------------------------
/// @brief    Operator ==
/// @param    pen: L'operand.
/// \return   True si son iguals.
///
bool Pen::operator == (
	const Pen &pen) const {

	return
		(_style == pen._style) &&
		(_color == pen._color) &&
		(_thickness == pen._thickness);
}
