#include "IconDrawing.hpp"

#include "room/AltoDrawing.hpp"
#include "room/DrawnShadows.hpp"
#include "splash/PixelArt.hpp"
#include "splash/SmalltalkScreen.hpp"
#include "splash/SplashPainter.hpp"


static const double   SIDE              = 2048.0 / 3;
static const PageSize SCREEN_OF_THE_ALTO(192, 256);
static const double   TOP_OF_THE_SCREEN = 108;
static const double   COLUMNS_OF_CELLS  = 24;
static const double   LINE_OF_TEXT      = 1;
static const double   CURSOR_DOT        = 7.0 / 12;

static const PixelArt MONITOR_OF_16_PIXELS({
  "   ##########   ",
  "  ##cccccccc##  ",
  "  #cddddddddc#  ",
  "  #cdwwwgggdc#  ",
  "  #cdwwwgggdc#  ",
  "  #cddddddddc#  ",
  "  #cdwwwwwwdc#  ",
  "  #cdw###wwdc#  ",
  "  #cdwwwwwwdc#  ",
  "  #cdw####wdc#  ",
  "  #cdwwwwwwdc#  ",
  "  #cdw##wwwdc#  ",
  "  #cddddddddc#  ",
  "  #cccccccccc#  ",
  "  ##cccccccc##  ",
  "   ##########   "
});

static const PixelArt MONITOR_OF_32_PIXELS({
  "                                ",
  "      ####################      ",
  "     #cccccccccccccccccccc#     ",
  "    #cccccccccccccccccccccc#    ",
  "    #cccddddddddddddddddccc#    ",
  "    #ccddddddddddddddddddcc#    ",
  "    #ccddggggggggggggggddcc#    ",
  "    #ccddg######gggggggddcc#    ",
  "    #ccddg#wwww#gggggggddcc#    ",
  "    #ccddg#wwww#gggggggddcc#    ",
  "    #ccddg#wwww#gggggggddcc#    ",
  "    #ccddg############gddcc#    ",
  "    #ccddg#wwwwwwwwww#gddcc#    ",
  "    #ccddg#wwwwwwwwww#gddcc#    ",
  "    #ccddg#w###w##www#gddcc#    ",
  "    #ccddg#wwwwwwwwww#gddcc#    ",
  "    #ccddg#w#####wwww#gddcc#    ",
  "    #ccddg#wwwwwwwwww#gddcc#    ",
  "    #ccddg#w##w####ww#gddcc#    ",
  "    #ccddg#wwwwwwwwww#gddcc#    ",
  "    #ccddg#w####wwwww#gddcc#    ",
  "    #ccddg#wwwwwwwwww#gddcc#    ",
  "    #ccddg#wwwwwwwwww#gddcc#    ",
  "    #ccddg############gddcc#    ",
  "    #ccddggggggggggggggddcc#    ",
  "    #ccddddddddddddddddddcc#    ",
  "    #cccddddddddddddddddccc#    ",
  "    #cccccccccccccccccccccc#    ",
  "    #cccccccccccccccccccccc#    ",
  "     #cccccccccccccccccccc#     ",
  "      ####################      ",
  "                                "
});

IconDrawing::IconDrawing() :
  _alto()
{
  addAlto();
}

void IconDrawing::add(const std::vector<DrawnBox>& boxes) {
  _alto.insert(_alto.end(), boxes.begin(), boxes.end());
}

void IconDrawing::addAlto() {
  const AltoDrawing           alto = AltoDrawing::of(AltoPortrait::WITH_KEYBOARD, SCREEN_OF_THE_ALTO, false);
  const PageSize              size = alto.size();
  const double                top  = TOP_OF_THE_SCREEN - alto.screenIn(PageRect(PagePoint(0, 0), size)).minY();
  const PageRect              body((SIDE - size.width()) / 2, top, size.width(), size.height());
  const std::vector<DrawnBox> pieces = alto.boxesIn(body);
  add(DrawnShadows::of(pieces, alto.unitIn(body)));
  add(pieces);
  addDesktopIn(alto.screenIn(body));
}

void IconDrawing::addDesktopIn(const PageRect& screen) {
  SmalltalkScreen desktop(screen, COLUMNS_OF_CELLS);
  desktop.addWindow(PageRect(1.5, 2.5, 11, 5));
  desktop.addLine(3, 4, 3, LINE_OF_TEXT);
  desktop.addLine(8, 4, 2, LINE_OF_TEXT);
  desktop.addWindow(PageRect(1.5, 7.5, 21, 22));
  const std::vector<std::vector<double>> panes = { { 3, 4, 2 }, { 4, 2, 3 }, { 2, 3, 4 } };
  for (size_t pane = 0; pane < panes.size(); pane++) {
    const double left = 1.5 + 7 * (double) pane;
    desktop.addWindow(PageRect(left, 7.5, 7, 9));
    for (size_t line = 0; line < panes[pane].size(); line++) {
      desktop.addLine(left + 1.5, 9.5 + 2.25 * (double) line, panes[pane][line], LINE_OF_TEXT);
    }
  }
  const std::vector<std::vector<double>> code = { { 4, 3 }, { 6, 2 }, { 3, 4 }, { 5, 3 } };
  for (size_t line = 0; line < code.size(); line++) {
    double left = 3;
    for (const double word : code[line]) {
      desktop.addLine(left, 19 + 2.5 * (double) line, word, LINE_OF_TEXT);
      left += word + 1;
    }
  }
  desktop.addCursor(16.25, 18.5, CURSOR_DOT);
  add(desktop.boxes());
}

ColorCanvas IconDrawing::painted(int pixels) const {
  return rowsPainted(pixels, 0, pixels);
}

ColorCanvas IconDrawing::rowsPainted(int pixels, int top, int height) const {
  switch (pixels) {
    case 16:
      return rowsOf(MONITOR_OF_16_PIXELS.boxesAt(PagePoint(0, 0), 1), 1, pixels, top, height);
    case 32:
      return rowsOf(MONITOR_OF_32_PIXELS.boxesAt(PagePoint(0, 0), 1), 1, pixels, top, height);
    default:
      return rowsOf(_alto, pixels / SIDE, pixels, top, height);
  }
}

ColorCanvas IconDrawing::rowsOf(const std::vector<DrawnBox>& boxes, double scale, int pixels, int top, int height) {
  SplashPainter painter(scale, pixels, top, height);
  painter.paint(boxes);
  return painter.canvas();
}
