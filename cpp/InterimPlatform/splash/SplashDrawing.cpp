#include "SplashDrawing.hpp"

#include "panels/PageSize.hpp"
#include "room/AltoDrawing.hpp"
#include "room/DrawingColors.hpp"
#include "room/DrawnShadows.hpp"
#include "splash/SplashPainter.hpp"

#include <algorithm>


static const PageSize SCREEN_OF_AN_ALTO(606, 808);
static const double   TOP_OF_THE_ALTO    = 42;
static const double   HEIGHT_OF_THE_ALTO = 730;
static const int      DESKTOP            = 0x9a9a9a;
static const double   EDGE_OF_THE_SCREEN = 1.5;
static const double   COLUMNS_OF_CELLS   = 148;
static const double   LINE_OF_TEXT       = 1.4;
static const double   LEADING            = 6;
static const PageRect MOTTO(253, 939, 262, 24);

static const std::vector<std::string> INTERIM = {
  "####                          ##           ",
  " ##          ##                            ",
  " ##  ## ##  ####  ####  ## ## ## ## ##  ## ",
  " ##  ### ##  ##  ##  ## ### # ## ### ### ##",
  " ##  ##  ##  ##  ##  ## ##    ## ##  ##  ##",
  " ##  ##  ##  ##  ###### ##    ## ##  ##  ##",
  " ##  ##  ##  ##  ##     ##    ## ##  ##  ##",
  " ##  ##  ##  ##  ##  ## ##    ## ##  ##  ##",
  "#### ##  ##   ##  ####  ##    ## ##  ##  ##"
};
static const PagePoint INTERIM_CORNER(189, 830);
static const double    INTERIM_DOT = 9;

static const std::vector<std::string> CURSOR = {
  "#       ",
  "##      ",
  "###     ",
  "####    ",
  "#####   ",
  "######  ",
  "####### ",
  "####    ",
  "## ##   ",
  "#  ##   ",
  "    ##  ",
  "    ##  ",
  "     ## ",
  "     ## ",
  "      ##",
  "      ##"
};
static const double CURSOR_DOT = 1.22;

SplashDrawing::SplashDrawing(const PNGPicture& motto) :
  _motto(motto),
  _boxes()
{
  addAlto();
  addDots(INTERIM, INTERIM_CORNER, INTERIM_DOT);
}

void SplashDrawing::addAlto() {
  const AltoDrawing           alto   = AltoDrawing::of(AltoPortrait::WHOLE, SCREEN_OF_AN_ALTO, false);
  const double                zoom   = HEIGHT_OF_THE_ALTO / alto.size().height();
  const double                width  = alto.size().width() * zoom;
  const PageRect              body((WIDTH - width) / 2, TOP_OF_THE_ALTO, width, HEIGHT_OF_THE_ALTO);
  const std::vector<DrawnBox> pieces = alto.boxesIn(body);
  _boxes = DrawnShadows::of(pieces, alto.unitIn(body));
  _boxes.insert(_boxes.end(), pieces.begin(), pieces.end());
  addDesktopIn(alto.screenIn(body));
}

void SplashDrawing::addDesktopIn(const PageRect& screen) {
  const double    cell = screen.width() / COLUMNS_OF_CELLS;
  const PagePoint corner(screen.minX(), screen.minY());
  _boxes.push_back(DrawnBox(screen, 0, DESKTOP, EDGE_OF_THE_SCREEN));
  addWindow(PageRect(13, 22, 33, 9), corner, cell);
  addLine(16, 26, 11, corner, cell);
  addLine(29, 26, 9, corner, cell);
  addWindow(PageRect(13, 31, 120, 120), corner, cell);
  const std::vector<std::vector<double>> panes = { { 10, 14, 8, 11, 14, 10 }, { 14, 8, 12, 8, 14, 8 }, { 8, 13, 10, 14, 8, 13 } };
  for (size_t pane = 0; pane < panes.size(); pane++) {
    const double left = 13 + 40 * (double) pane;
    addWindow(PageRect(left, 31, 40, 41), corner, cell);
    for (size_t line = 0; line < panes[pane].size(); line++) {
      addLine(left + 3, 35 + LEADING * (double) line, panes[pane][line], corner, cell);
    }
  }
  const std::vector<std::vector<double>> code = { { 10, 6, 14 }, { 10, 16 }, { 16, 6 }, { 8, 18, 6 }, { 16, 10 }, { 10, 12 } };
  for (size_t line = 0; line < code.size(); line++) {
    double left = 16;
    for (const double word : code[line]) {
      addLine(left, 77 + LEADING * (double) line, word, corner, cell);
      left += word + 3;
    }
  }
  addWindow(PageRect(101, 151, 20, 7), corner, cell);
  addWindow(PageRect(101, 157, 40, 28), corner, cell);
  addLine(105, 163, 16, corner, cell);
  addLine(105, 169, 10, corner, cell);
  addLine(105, 175, 14, corner, cell);
  addDots(CURSOR, PagePoint(corner.x() + 98 * cell, corner.y() + 93 * cell), CURSOR_DOT * cell);
}

void SplashDrawing::addWindow(const PageRect& window, const PagePoint& corner, double cell) {
  _boxes.push_back(DrawnBox(PageRect(corner.x() + (window.minX() - 0.5) * cell, corner.y() + (window.minY() - 0.5) * cell, (window.width() + 1) * cell, (window.height() + 1) * cell), 0, DrawingColors::WHITE, cell));
}

void SplashDrawing::addLine(double x, double y, double width, const PagePoint& corner, double cell) {
  _boxes.push_back(DrawnBox(PageRect(corner.x() + x * cell, corner.y() + y * cell, width * cell, LINE_OF_TEXT * cell), 0, DrawingColors::INK, 0));
}

void SplashDrawing::addDots(const std::vector<std::string>& dots, const PagePoint& corner, double dot) {
  for (size_t row = 0; row < dots.size(); row++) {
    size_t first = dots[row].find('#');
    while (first != std::string::npos) {
      const size_t after = std::min(dots[row].find(' ', first), dots[row].size());
      _boxes.push_back(DrawnBox(PageRect(corner.x() + (double) first * dot, corner.y() + (double) row * dot, (double) (after - first) * dot, dot), 0, DrawingColors::INK, 0));
      first = dots[row].find('#', after);
    }
  }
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
