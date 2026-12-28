module;

#include <cstdio>


export module App.Services.Display;

import App.Hardware;
import Eos.Controllers.Display.Drivers.ILI9341LTDC;
import Eos.Controllers.Display.Buffers.ColorDMA2D;
import Eos.Hardware.GPIO;
import Eos.Hardware.SPI;
import Eos.Hardware.LTDC;
import Eos.Math;
import Eos.Services.Service;
import Eos.System.Core.Task;
import Eos.System.Core.Ticks;
import Eos.System.Core.Kernel;
import Eos.System.Graphics;
import Eos.System.Graphics.Color;
import Eos.System.Graphics.ColorDefinitions;
import Eos.Types;


using namespace eos;
using namespace eos::hardware::ltdc;


export namespace app {

	class DisplayService: public Service {
	    private:
			static constexpr UInt32 _displayWidth = 240;
			static constexpr UInt32 _displayHeight = 320;
			static constexpr UInt32 _displayBuffer = 0xD0000000;

			static constexpr auto DISPLAY_HSYNC_POL = LTDCDevice::PinPolarity::activeLow;  // HSync polarity
			static constexpr auto DISPLAY_VSYNC_POL = LTDCDevice::PinPolarity::activeLow;  // VSync polarity
			static constexpr auto DISPLAY_DE_POL    = LTDCDevice::PinPolarity::activeLow;  // DE polarity
			static constexpr auto DISPLAY_PC_POL    = LTDCDevice::PinPolarity::activeLow;  // PC polarity

			static constexpr auto DISPLAY_WIDTH  	= 240; // Amplada fisica de la pantalla
			static constexpr auto DISPLAY_HEIGHT    = 320; // Alçada fisica de la pantall
			static constexpr auto DISPLAY_HSYNC     = 9;   // Horizontal sync
			static constexpr auto DISPLAY_VSYNC     = 1;   // Vertical sync
			static constexpr auto DISPLAY_HBP       = 29;  // Horizontal back Porch
			static constexpr auto DISPLAY_VBP       = 3;   // Vertical back Porch
			static constexpr auto DISPLAY_HFP       = 2;   // Horizontal front Porch
			static constexpr auto DISPLAY_VFP       = 2;   // Vertical front Porch

			static constexpr UInt32 _randSeed = 157329534;

			DisplayDriver *_driver;
	        Graphics *_graphics;
	        Text _text;
	        int _maxX;
	        int _maxY;
	        int _orientation;
	        int _loopCount;

	        Ticks _pointsTicks;
	        Ticks _horizontalLinesTicks;
	        Ticks _verticalLinesTicks;
	        Ticks _linesTicks;
	        Ticks _rectanglesTicks;
	        Ticks _filledRectanglesTicks;
	        Ticks _ellipsesTicks;
	        Ticks _filledEllipsesTicks;
	        Ticks _polygonsTicks;
	        Ticks _filledPolygonsTicks;
	        Ticks _bitmapTicks;

	    public:
	        DisplayService();

	    protected:
	        void onExecute() override;

	    private:
	        void drawBackground(const char *title);
	        void testColors();
	        void testOpacity();
	        void testPoints();
	        void testLines();
	        void testThickLines();
	        void testRectangles();
	        void testEllipses();
	        void testPolygons();
	        void testBitmaps();

			UInt32 toMS(Ticks ticks);
	};
}


using namespace app;
using namespace eos;
using namespace eos::hardware::gpio;
using namespace eos::hardware::ltdc;
using namespace eos::hardware::spi;


static constexpr auto TEST_ORIENTATION = true;
static constexpr auto TEST_OPACITY = true;
static constexpr auto TEST_COLORS = true;
static constexpr auto TEST_POINTS = true;
static constexpr auto TEST_LINES = true;
static constexpr auto TEST_THICKLINES = false;
static constexpr auto TEST_RECTANGLES = true;
static constexpr auto TEST_ELLIPSES = true;
static constexpr auto TEST_POLYGONS = true;
static constexpr auto TEST_BITMAPS = false;
static constexpr auto SHOW_RESULTS = true;

// Parametres d'inicialitzacio per interficie LTDC
//
using Op  = DisplayDevice_ILI9341::OpCode;
using Cmd = DisplayDevice_ILI9341::Command;

static const UInt8 initCommands[] = {

	// Reset
	1, Cmd::SOFTWARE_RESET,
	Op::DELAY, 250,
	Op::DELAY, 250,

	// Inicialitzacio del chip
	//
	2, Cmd::PUMP_RATIO_CONTROL,           0x20,
	6, Cmd::POWER_CONTROL_A,              0x39, 0x2C, 0x00, 0x34, 0x62,
	4, Cmd::POWER_CONTROL_B,              0x00, 0xC1, 0x30,
	5, Cmd::POWER_ON_SEQUENCE_CONTROL,    0x64, 0x03, 0x12, 0x81,
	2, Cmd::POWER_CONTROL_1,              0x23,
	2, Cmd::POWER_CONTROL_2,              0x10,
	3, Cmd::FRAME_RATE_CONTROL_1,         0x00, 0x18,
	4, Cmd::DRIVER_TIMING_CONTROL_A,      0x85, 0x00, 0x78,
	3, Cmd::DRIVER_TIMING_CONTROL_B,      0x00, 0x00,
	3, Cmd::VCOM_CONTROL_1,               0x3E, 0x28,
	2, Cmd::VCOM_CONTROL_2,               0x86,

	// Interficie i format de pixels
	//
	2, Cmd::PIXEL_FORMAT_SET,             0x55,
	2, Cmd::MEMORY_ACCESS_CONTROL,        0xC8,
	2, Cmd::RGB_INTERFACE_SIGNAL_CONTROL, 0xC2,
	5, Cmd::DISPLAY_FUNCTION_CONTROL,     0x0A, 0xA7, 0x27, 0x04,
	4, Cmd::INTERFACE_CONTROL,            0x01, 0x00, 0x06,

	// Senyal TEAR-OFF
	//
	2, Cmd::TEARING_EFFECT_LINE_ON,       0,

	// Correccio GAMMA
	//
	2, Cmd::ENABLE_3G,                    0x00,
	2, Cmd::GAMMA_SET,                    0x01,
	16, Cmd::POSITIVE_GAMMA_CORRECTION,   0x0F, 0x31, 0x2B, 0x0C, 0x0E, 0x08, 0x4E,
	                                      0xF1, 0x37, 0x07, 0x10, 0x03, 0x0E, 0x09, 0x00,
	16, Cmd::NEGATIVE_GAMMA_CORRECTION,   0x00, 0x0E, 0x14, 0x03, 0x11, 0x07, 0x31,
										  0xC1, 0x48, 0x08, 0x0F, 0x0C, 0x31, 0x36, 0x0F,
	Op::END
};


static Color __getRandomColor() {

	UInt32 c = Math::rand();
	return Color::fromRGB((c & 0x00FF0000) >> 16, (c & 0x0000FF00) >> 8, c & 0x000000FF);
}


/// ----------------------------------------------------------------------
/// \brief Constructor de l'objecte.
/// \param application: Aplicacio al que pertany el servei.
///
DisplayService::DisplayService():
	_text(Font("Consolas", 14, FontStyle::regular), Text::HorizontalAlign::left),
	_orientation(0) {

	_text.setForeground(Brush(Colors::yellow));
}


///-----------------------------------------------------------------------
/// \brief Executa les tasques del servei
///
void DisplayService::onExecute() {

    // Inicialitza el pin CS
    //
    pinCS->initOutput(OutputType::pushPull, PullUpDown::none, Speed::fast, true);

    // Inicialitza el pin RS
    //
    pinRS->initOutput(OutputType::pushPull, PullUpDown::none, Speed::fast, false);

    // Inicialitza el dispositiu SPI
    //
    devSPI->initPinSCK<PinSCK>();
    devSPI->initPinMOSI<PinMOSI>();
    devSPI->initMaster(
		SPIDevice::ClkPolarity::high,
		SPIDevice::ClkPhase::edge1,
		SPIDevice::WordSize::ws8,
		SPIDevice::FirstBit::msb,
		SPIDevice::ClockDivider::div8);

	// Inicialitza el dispositiu ILI9341
	//
    auto devILI9341 = new DisplayDevice_ILI9341_SPI(pinCS, pinRS, nullptr, devSPI);
    devILI9341->initialize(initCommands, sizeof(initCommands) / sizeof(initCommands[0]));

	constexpr int frameBufferLineBytes = (_displayWidth * Color::bytes + 63) & 0xFFFFFFC0;
	constexpr int frameBufferPitch = frameBufferLineBytes / Color::bytes;

    // Inicialitza el buffer del display
    //
	auto *frameBuffer = new DisplayBuffer_ColorDMA2D(
		_displayWidth,
		_displayHeight,
		frameBufferPitch,
		DisplayBuffer::Orientation::normal,
		reinterpret_cast<void*>(_displayBuffer));

    // Inicialitza el dispositiu LTDC
    //
    devLTDC->initPinDE<PinDE, pinDEPolarity>();
    devLTDC->initPinHSYNC<PinHSYNC, pinHSYNCPolarity>();
    devLTDC->initPinVSYNC<PinVSYNC, pinVSYNCPolarity>();
    devLTDC->initPinPC<PinPC, pinPCPolarity>();
    devLTDC->initPinRX<PinR2, PinR3, PinR4, PinR5, PinR6, PinR7>();
    devLTDC->initPinGX<PinG2, PinG3, PinG4, PinG5, PinG6, PinG7>();
    devLTDC->initPinBX<PinB2, PinB3, PinB4, PinB5, PinB6, PinB7>();
    devLTDC->initialize(_displayWidth, _displayHeight, DISPLAY_HSYNC, DISPLAY_VSYNC, DISPLAY_HBP, DISPLAY_VBP, DISPLAY_HFP, DISPLAY_VFP);
    devLTDC->setBackgroundColor(Color::fromRGB(0, 0, 255));

	constexpr PixelFormat pixelFormat =
		Color::format == ColorFormat::argb8888 ? PixelFormat::argb8888 :
		Color::format == ColorFormat::argb4444 ? PixelFormat::argb4444 :
		Color::format == ColorFormat::argb1555 ? PixelFormat::argb1555 :
		Color::format == ColorFormat::rgb888 ? PixelFormat::rgb888 :
		Color::format == ColorFormat::al88 ? PixelFormat::al88 :
		Color::format == ColorFormat::al44 ? PixelFormat::al44 :
		Color::format == ColorFormat::l8 ? PixelFormat::l8 :
        				 PixelFormat::rgb565;
	devLTDCLayer->setWindow(0, 0, _displayWidth, _displayHeight);
	devLTDCLayer->setFrameFormat(
		pixelFormat,
		_displayWidth * Color::bytes,
		((_displayWidth * Color::bytes) + 63) & 0xFFFFFFC0,
		_displayHeight);
    devLTDCLayer->setFrameBuffer(reinterpret_cast<void*>(frameBuffer->getBuffer()));
	devLTDCLayer->enable();

	devLTDC->reload();

    // Inicialitza el driver de pantalla
    //
	_driver = new DisplayDriver_ILI9341LTDC(devILI9341, devLTDC, devLTDCLayer, frameBuffer);
	_driver->initialize();
	_driver->enable();

    // Inicialitza el controlador de grafics
    //
    _graphics = new Graphics(_driver);

	Math::srand(_randSeed);

    _pointsTicks = Ticks::zero();
    _horizontalLinesTicks = Ticks::zero();
    _verticalLinesTicks = Ticks::zero();
    _linesTicks = Ticks::zero();
    _rectanglesTicks = Ticks::zero();
    _filledRectanglesTicks = Ticks::zero();
    _ellipsesTicks = Ticks::zero();
    _filledEllipsesTicks = Ticks::zero();

    while (!stopSignal()) {

		if constexpr (TEST_ORIENTATION)
			frameBuffer->setOrientation(DisplayBuffer::Orientation((_orientation++) & 0b11));

	    _maxX = _graphics->getMaxX();
	    _maxY = _graphics->getMaxY();

		if constexpr (TEST_COLORS)
			testColors();

		if constexpr (TEST_OPACITY)
			testOpacity();

		if constexpr (TEST_POINTS)
			testPoints();

		if constexpr (TEST_LINES)
			testLines();

		if constexpr (TEST_THICKLINES)
			testThickLines();

		if constexpr (TEST_RECTANGLES)
			testRectangles();

		if constexpr (TEST_ELLIPSES)
			testEllipses();

		if constexpr (TEST_POLYGONS)
			testPolygons();

		if constexpr(TEST_BITMAPS)
			testBitmaps();

		if constexpr (SHOW_RESULTS) {
			// Show results
			//
			drawBackground("Results");
			Task::delay(Ticks::fromMiliseconds(250));

			char lineBuffer[30];
			int y = 35;

			sprintf(lineBuffer, "Points        %lu ms", toMS(_pointsTicks));
			_text.setText(lineBuffer);
			_graphics->paintText(Point(10, y), _text); y += 20;

			sprintf(lineBuffer, "V. lines      %lu ms", toMS(_verticalLinesTicks));
			_text.setText(lineBuffer);
			_graphics->paintText(Point(10, y), _text); y += 20;

			sprintf(lineBuffer, "H. lines      %lu ms", toMS(_horizontalLinesTicks));
			_text.setText(lineBuffer);
			_graphics->paintText(Point(10, y), _text); y += 20;

			sprintf(lineBuffer, "Lines         %lu ms", toMS(_linesTicks));
			_text.setText(lineBuffer);
			_graphics->paintText(Point(10, y), _text); y += 20;

			sprintf(lineBuffer, "Rectangles    %lu ms", toMS(_rectanglesTicks));
			_text.setText(lineBuffer);
			_graphics->paintText(Point(10, y), _text); y += 20;

			sprintf(lineBuffer, "F. rectangles %lu ms", toMS(_filledRectanglesTicks));
			_text.setText(lineBuffer);
			_graphics->paintText(Point(10, y), _text); y += 20;

			sprintf(lineBuffer, "Ellipses      %lu ms", toMS(_ellipsesTicks));
			_text.setText(lineBuffer);
			_graphics->paintText(Point(10, y), _text); y += 20;

			sprintf(lineBuffer, "F. ellipses   %lu ms", toMS(_filledEllipsesTicks));
			_text.setText(lineBuffer);
			_graphics->paintText(Point(10, y), _text); y += 20;

			Task::delay(Ticks::fromMiliseconds(5000));
		}
    }
}


/// ----------------------------------------------------------------------
/// \brief    Dibuixa els fons de pantalla.
///
void DisplayService::drawBackground(
    const char* title) {

	_graphics->resetClip();
    _graphics->clear(Colors::black);
    _graphics->drawRectangle(0, 0, _maxX, _maxY, Colors::red);
    _graphics->drawLine(_maxX, 20, 0, 20, Colors::red);

    _text.setText(title, -1);
    _graphics->paintText(Point(4, 0), _text);

    _graphics->drawRectangle(7, 27, _maxX - 10, _maxY - 10, Colors::red);
}


/// ---------------------------------------------------------------------------
/// @brief    Test de colors i transparencia
///
void DisplayService::testColors() {

	drawBackground("Colors");
	Task::delay(Ticks::fromMiliseconds(250));

	_graphics->setClip(8, 28, _maxX - 11, _maxY - 11);

	int barWidth = _maxX - 45;
	int barHeight = 45;

	int x = ((_maxX + 1) - barWidth) / 2;
	int y = 40;
	int w = barWidth;
	int h = barHeight;

	_graphics->drawRectangle(x, y, x + w, y + h, Color::fromRGB(255, 0, 0));
	_graphics->drawRectangle(x, y + 50, x + w, y + 50 + h, Color::fromRGB(0, 255, 0));
	_graphics->drawRectangle(x, y + 100, x + w, y + 100 + h, Color::fromRGB(0, 0, 255));
	_graphics->drawRectangle(x, y + 150, x + w, y + 150 + h, Color::fromRGB(255, 255, 255));

	y = 41;
	h = barHeight - 2;
	int hh = h / 2;

	for (int i = 1; i < barWidth; i++) {

		int c = i * 256 / barWidth;

		_graphics->fillRectangle(x + i, y,             x + i,  y + hh,       Color::fromRGB(c, 0, 0));
		_graphics->fillRectangle(x + i, y + hh,        x + i,  y + h,        Color::fromRGB(255 - c, 0, 0));

		_graphics->fillRectangle(x + i, y + 50,        x + i,  y + 50 + hh,  Color::fromRGB(0, c, 0));
		_graphics->fillRectangle(x + i, y + hh + 50,   x + i,  y + 50 + h,   Color::fromRGB(0, 255 - c, 0));

		_graphics->fillRectangle(x + i, y + 100,       x + i,  y + 100 + hh, Color::fromRGB(0, 0, c));
		_graphics->fillRectangle(x + i, y + hh + 100,  x + i,  y + 100 + h,  Color::fromRGB(0, 0, 255 - c));

		_graphics->fillRectangle(x + i, y + 150,       x + i,  y + 150 + hh, Color::fromRGB(c, c, c));
		_graphics->fillRectangle(x + i, y + hh + 150,  x + i,  y + 150 + h,  Color::fromRGB(255 - c, 255 - c, 255 - c));
	}

	Task::delay(Ticks::fromMiliseconds(2500));
}

/// ----------------------------------------------------------------------
/// \brief    Test d'opacitat.
///
void DisplayService::testOpacity() {

	constexpr int w = 74;
	constexpr int dd = w / 2;

	drawBackground("Opacity");
	Task::delay(Ticks::fromMiliseconds(250));

	UInt8 opacity = 128;

	Color colors[3];
	colors[0] = Color::fromARGB(opacity, 255, 0, 0);
	colors[1] = Color::fromARGB(opacity, 0, 255, 0);
	colors[2] = Color::fromARGB(opacity, 0, 0, 255);

	_graphics->setClip(8, 28, _maxX - 11, _maxY - 11);

	int x = 40;
	int y = 40;

	_graphics->fillRectangle(Point(x, y), Size(w + (dd * 2), w + (dd * 2)), Colors::white);

	for (int i = 0; i < 3; i++) {
		_graphics->fillRectangle(Point(x, y), Size(w, w), colors[i]);
		x += dd;
		y += dd;
	}

	Task::delay(Ticks::fromMiliseconds(2500));
}


/// ----------------------------------------------------------------------
/// \brief    Test de punts aleatoris.
///
void DisplayService::testPoints() {

	Ticks ticks;

	drawBackground("Random points");
	Task::delay(Ticks::fromMiliseconds(250));

    _graphics->setClip(8, 28, _maxX - 11, _maxY - 11);

    Math::srand(_randSeed);
    ticks = Ticks::now();
    for (int i = 0; i < 50000; i++) {
        int x = Math::rand() % _maxX;
        int y = Math::rand() % _maxY;

        Color c = __getRandomColor();
        _graphics->drawPoint(x, y, c);
    }
    _pointsTicks = Ticks::now() - ticks;
    Task::delay(Ticks::fromMiliseconds(250));

    Math::srand(_randSeed);
    for (int i = 0; i < 50000; i++) {
        int x = Math::rand() % _maxX;
        int y = Math::rand() % _maxY;

        Math::rand(); // Mantre la sequencia de 3 rand's per cicle

        _graphics->drawPoint(x, y, Colors::black);
    }

    Task::delay(Ticks::fromMiliseconds(250));
}


/// ----------------------------------------------------------------------
/// \brief    Test de linies.
///
void DisplayService::testLines() {

	Ticks ticks;

	// Vertical lines
    //
    drawBackground("Vertical lines");
    Task::delay(Ticks::fromMiliseconds(250));

    _graphics->setClip(8, 28, _maxX - 11, _maxY - 11);
    ticks = Ticks::now();
    for (int i = 0; i < 5000; i++) {
        int x = Math::rand() % _maxX;
        int y1 = Math::rand() % _maxY;
        int y2 = Math::rand() % _maxY;

        Color c = __getRandomColor();
        _graphics->drawVLine(x, y1, y2, c);
    }
    _verticalLinesTicks = Ticks::now() - ticks;
    Task::delay(Ticks::fromMiliseconds(1000));

    // Horizontal lines
    //
    drawBackground("Horizontal lines");
    Task::delay(Ticks::fromMiliseconds(250));

    _graphics->setClip(8, 28, _maxX - 11, _maxY - 11);
    ticks = Ticks::now();
    for (int i = 0; i < 5000; i++) {
        int x1 = Math::rand() % _maxX;
        int x2 = Math::rand() % _maxY;
        int y = Math::rand() % _maxY;

        Color c = __getRandomColor();
        _graphics->drawHLine(x1, x2, y, c);
    }
    _horizontalLinesTicks = Ticks::now() - ticks;
    Task::delay(Ticks::fromMiliseconds(1000));

    // Lines
    //
    drawBackground("Random lines");
    Task::delay(Ticks::fromMiliseconds(250));

    _graphics->setClip(8, 28, _maxX - 11, _maxY - 11);
    ticks = Ticks::now();
    for (int i = 0; i < 5000; i++) {
        int x1 = Math::rand() % _maxX;
        int y1 = Math::rand() % _maxY;
        int x2 = Math::rand() % _maxX;
        int y2 = Math::rand() % _maxY;

        Color c = __getRandomColor();
        _graphics->drawLine(x1, y1, x2, y2, c);
    }
    _linesTicks = Ticks::now() - ticks;
    Task::delay(Ticks::fromMiliseconds(1000));
}


/// ----------------------------------------------------------------------
/// \brief    Test de linies amples.
///
void DisplayService::testThickLines() {

	// Thick lines
    //
    drawBackground("Thick lines");
    Task::delay(Ticks::fromMiliseconds(250));

    _graphics->setClip(8, 28, _maxX - 11, _maxY - 11);

    _graphics->drawLine(10, 10, 200, 376, 5, Colors::white);

    Task::delay(Ticks::fromMiliseconds(1000));
}


/// ----------------------------------------------------------------------
/// \brief    Test de rectangles.
///
void DisplayService::testRectangles() {

	Ticks ticks;

	// Restangles buits
	//
	drawBackground("Rectangles");
    Task::delay(Ticks::fromMiliseconds(250));

    _graphics->setClip(8, 28, _maxX - 11, _maxY - 11);
    ticks = Ticks::now();
    for (int i = 0; i < 1000; i++) {
        int x1 = Math::rand() % _maxX;
        int y1 = Math::rand() % _maxY;
        int x2 = x1 + Math::rand() % 150;
        int y2 = y1 + Math::rand() % 150;

        Color c = __getRandomColor();
        _graphics->drawRectangle(x1, y1, x2, y2, c);
    }
    _rectanglesTicks = Ticks::now() - ticks;
    Task::delay(Ticks::fromMiliseconds(1000));

    // Rectangles plens
    //
    drawBackground("Filled rectangles");
    Task::delay(Ticks::fromMiliseconds(250));

    _graphics->setClip(8, 28, _maxX - 11, _maxY - 11);
    ticks = Ticks::now();
    for (int i = 0; i < 1000; i++) {
        int x1 = Math::rand() % _maxX;
        int y1 = Math::rand() % _maxY;
        int x2 = x1 + Math::rand() % 150;
        int y2 = y1 + Math::rand() % 150;

        Color c = __getRandomColor();
        _graphics->fillRectangle(x1, y1, x2, y2, c);
    }
    _filledRectanglesTicks = Ticks::now() - ticks;
    Task::delay(Ticks::fromMiliseconds(1000));
}


/// ----------------------------------------------------------------------
/// \brief    Test de rectangles.
///
void DisplayService::testEllipses() {

	Ticks ticks;

    // El·lipses buides
    //
    drawBackground("Ellipses");
    Task::delay(Ticks::fromMiliseconds(250));

    _graphics->setClip(8, 28, _maxX - 11, _maxY - 11);
    ticks = Ticks::now();
    for (int i = 0; i < 1000; i++) {
        int cx = Math::rand() % _maxX;
        int cy = Math::rand() % _maxY;
        int rx = (Math::rand() % 60) + 3;
        int ry = (Math::rand() % 60) + 3;

        Color c = __getRandomColor();
        _graphics->drawEllipse(cx - rx, cy - ry, cx + rx, cy + ry, c);
    }
    _ellipsesTicks = Ticks::now() - ticks;
    Task::delay(Ticks::fromMiliseconds(1000));

    // Elipses plenes
    //
    drawBackground("Filled ellipses");
    Task::delay(Ticks::fromMiliseconds(250));

    _graphics->setClip(8, 28, _maxX - 11, _maxY - 11);
    ticks = Ticks::now();
    for (int i = 0; i < 1000; i++) {
        int cx = Math::rand() % _maxX;
        int cy = Math::rand() % _maxY;
        int rx = (Math::rand() % 60) + 3;
        int ry = (Math::rand() % 60) + 3;

        Color c = __getRandomColor();
       	_graphics->fillEllipse(cx - rx, cy - ry, cx + rx, cy + ry, c);
    }
    _filledEllipsesTicks = Ticks::now() - ticks;
    Task::delay(Ticks::fromMiliseconds(1000));
}


/// ----------------------------------------------------------------------
/// \brief    Test de poligons.
///
void DisplayService::testPolygons() {

	Ticks ticks;
	static Point __points[8] = {
		{100, 100},
		{100, 160},
		{160, 200},
		{280, 100},
		{280, 160},
		{220, 100},
	};

    // Poligons buides
    //
    drawBackground("Polygons");
    Task::delay(Ticks::fromMiliseconds(250));

    _graphics->setClip(8, 28, _maxX - 11, _maxY - 11);
    ticks = Ticks::now();
    for (int i = 0; i < 1; i++) {

        Color c = __getRandomColor();
    	_graphics->drawPolygon(__points, 6, c);
    }
    _polygonsTicks = Ticks::now() - ticks;
    Task::delay(Ticks::fromMiliseconds(1000));

    // Elipses plenes
    //
    drawBackground("Filled polygons");
    Task::delay(Ticks::fromMiliseconds(250));

    _graphics->setClip(8, 28, _maxX - 11, _maxY - 11);
    ticks = Ticks::now();
    for (int i = 0; i < 1; i++) {

    	Color c = __getRandomColor();
    	_graphics->fillPolygon(__points, 6, c);
    }
    _filledPolygonsTicks = Ticks::now() - ticks;
    Task::delay(Ticks::fromMiliseconds(1000));
}


extern "C" const unsigned char *bitmap1;

/// ----------------------------------------------------------------------
/// \brief    Test de bitmaps
///
void DisplayService::testBitmaps() {

	Ticks ticks;
	const UInt8 *data = bitmap1;

	int width = (int) (data[0] | (data[1] << 8));
	int height = (int) (data[2] | (data[3] << 8));
	//int flags = (int) (data[4] | (data[5] << 8));

	Bitmap bitmap(width, height, ColorFormat::rgb565, &data[6]);

	drawBackground("Bitmaps");
    Task::delay(Ticks::fromMiliseconds(250));

    _graphics->setClip(8, 28, _maxX - 11, _maxY - 11);

    ticks = Ticks::now();

    int x = (_maxX + 1) / 2;
    int y = (_maxY + 1) / 2;
	_graphics->drawBitmap(
		x - bitmap.getWidth() / 2,
		y - bitmap.getHeight() / 2,
		bitmap);

    _bitmapTicks = Ticks::now() - ticks;
    Task::delay(Ticks::fromMiliseconds(1000));
}


UInt32 DisplayService::toMS(
	Ticks ticks) {

	return (UInt32) ticks;
}
