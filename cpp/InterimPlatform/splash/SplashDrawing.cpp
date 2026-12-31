#include "SplashDrawing.hpp"

#include "panels/PageSize.hpp"
#include "room/AltoDrawing.hpp"
#include "room/DrawingColors.hpp"
#include "room/DrawnShadows.hpp"
#include "splash/PixelArt.hpp"
#include "splash/SmalltalkScreen.hpp"
#include "splash/SplashPainter.hpp"


static const PageSize SCREEN_OF_AN_ALTO(606, 808);
static const double   TOP_OF_THE_ALTO    = 42;
static const double   HEIGHT_OF_THE_ALTO = 730;
static const double   COLUMNS_OF_CELLS   = 148;
static const double   LINE_OF_TEXT       = 1.4;
static const double   LEADING            = 6;
static const PageRect MOTTO(253, 939, 262, 24);

static const PixelArt INTERIM({
  "####                          ##           ",
  " ##          ##                            ",
  " ##  ## ##  ####  ####  ## ## ## ## ##  ## ",
  " ##  ### ##  ##  ##  ## ### # ## ### ### ##",
  " ##  ##  ##  ##  ##  ## ##    ## ##  ##  ##",
  " ##  ##  ##  ##  ###### ##    ## ##  ##  ##",
  " ##  ##  ##  ##  ##     ##    ## ##  ##  ##",
  " ##  ##  ##  ##  ##  ## ##    ## ##  ##  ##",
  "#### ##  ##   ##  ####  ##    ## ##  ##  ##"
});
static const PagePoint INTERIM_CORNER(189, 830);
static const double    INTERIM_DOT = 9;
static const double    CURSOR_DOT  = 1.22;

SplashDrawing::SplashDrawing(const PNGPicture& motto) :
  _motto(motto),
  _boxes()
{
  addAlto();
  add(INTERIM.boxesAt(INTERIM_CORNER, INTERIM_DOT));
}

void SplashDrawing::addAlto() {
  const AltoDrawing           alto   = AltoDrawing::of(AltoPortrait::WHOLE, SCREEN_OF_AN_ALTO, false);
  const double                zoom   = HEIGHT_OF_THE_ALTO / alto.size().height();
  const double                width  = alto.size().width() * zoom;
  const PageRect              body((WIDTH - width) / 2, TOP_OF_THE_ALTO, width, HEIGHT_OF_THE_ALTO);
  const std::vector<DrawnBox> pieces = alto.boxesIn(body);
  _boxes = DrawnShadows::of(pieces, alto.unitIn(body));
  add(pieces);
  addDesktopIn(alto.screenIn(body));
}

void SplashDrawing::addDesktopIn(const PageRect& screen) {
  SmalltalkScreen desktop(screen, COLUMNS_OF_CELLS);
  desktop.addWindow(PageRect(13, 22, 33, 9));
  desktop.addLine(16, 26, 11, LINE_OF_TEXT);
  desktop.addLine(29, 26, 9, LINE_OF_TEXT);
  desktop.addWindow(PageRect(13, 31, 120, 120));
  const std::vector<std::vector<double>> panes = { { 10, 14, 8, 11, 14, 10 }, { 14, 8, 12, 8, 14, 8 }, { 8, 13, 10, 14, 8, 13 } };
  for (size_t pane = 0; pane < panes.size(); pane++) {
    const double left = 13 + 40 * (double) pane;
    desktop.addWindow(PageRect(left, 31, 40, 41));
    for (size_t line = 0; line < panes[pane].size(); line++) {
      desktop.addLine(left + 3, 35 + LEADING * (double) line, panes[pane][line], LINE_OF_TEXT);
    }
  }
  const std::vector<std::vector<double>> code = { { 10, 6, 14 }, { 10, 16 }, { 16, 6 }, { 8, 18, 6 }, { 16, 10 }, { 10, 12 } };
  for (size_t line = 0; line < code.size(); line++) {
    double left = 16;
    for (const double word : code[line]) {
      desktop.addLine(left, 77 + LEADING * (double) line, word, LINE_OF_TEXT);
      left += word + 3;
    }
  }
  desktop.addWindow(PageRect(101, 151, 20, 7));
  desktop.addWindow(PageRect(101, 157, 40, 28));
  desktop.addLine(105, 163, 16, LINE_OF_TEXT);
  desktop.addLine(105, 169, 10, LINE_OF_TEXT);
  desktop.addLine(105, 175, 14, LINE_OF_TEXT);
  desktop.addCursor(98, 93, CURSOR_DOT);
  add(desktop.boxes());
}

void SplashDrawing::add(const std::vector<DrawnBox>& boxes) {
  _boxes.insert(_boxes.end(), boxes.begin(), boxes.end());
}

ColorCanvas SplashDrawing::painted(int scale) const {
  return rowsPainted(scale, 0, HEIGHT * scale);
}

ColorCanvas SplashDrawing::rowsPainted(int scale, int top, int height) const {
  SplashPainter painter(scale, WIDTH * scale, top, height);
  painter.paint(_boxes);
  painter.stamp(_motto, MOTTO, DrawingColors::INK);
  return painter.canvas();
}
