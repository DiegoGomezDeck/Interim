#include "DeviceDrawing.hpp"

#include "room/DrawingColors.hpp"

#include <algorithm>


static const int    INK      = DrawingColors::INK;
static const int    CREAM    = DrawingColors::CREAM;
static const int    CHARCOAL = DrawingColors::CHARCOAL;
static const int    KEY      = DrawingColors::KEY;
static const int    PACK     = DrawingColors::PACK;
static const int    GREY     = DrawingColors::GREY;
static const int    METAL    = DrawingColors::METAL;
static const int    BLUE     = DrawingColors::BLUE;
static const int    YELLOW   = DrawingColors::YELLOW;
static const int    GREEN    = DrawingColors::GREEN;
static const int    RED      = DrawingColors::RED;
static const double OUTLINE  = 2;
static const double THIN     = 0.5;

DeviceDrawing::DeviceDrawing(const PageSize& size) :
  _size(size),
  _boxes(),
  _lamp(0, 0, 0, 0),
  _soundSource(size.width() / 2, size.height() / 2),
  _glass(0, 0, 0, 0)
{
}

DeviceDrawing DeviceDrawing::of(DeviceKind kind) {
  return of(kind, DeviceState::READY);
}

DeviceDrawing DeviceDrawing::of(DeviceKind kind, DeviceState state) {
  switch (kind) {
    case DeviceKind::AUDIO_DAC:
      return audioDAC();
    case DeviceKind::LOUDSPEAKER:
      return loudspeaker();
    case DeviceKind::HYTYPE:
      return hyType();
    case DeviceKind::FIRST_DIABLO:
    case DeviceKind::SECOND_DIABLO:
      return diablo(state);
    case DeviceKind::TRIDENT_T80:
      return tridentT80(state);
    case DeviceKind::TRIDENT_T300:
      return tridentT300(state);
    case DeviceKind::DOVER:
      return dover(state);
  }
  return dover(state);
}

DeviceDrawing DeviceDrawing::audioDAC() {
  DeviceDrawing drawing(PageSize(150, 62));
  drawing.add(PageRect(0, 0, 150, 62), 5, CHARCOAL, OUTLINE);
  drawing.addKnobs(PageRect(12, 14, 34, 34), 48, 2, CREAM);
  drawing.addLamp(PagePoint(123, 31), 9);
  return drawing;
}

DeviceDrawing DeviceDrawing::loudspeaker() {
  DeviceDrawing drawing(PageSize(130, 190));
  drawing.add(PageRect(0, 0, 130, 190), 10, CREAM, OUTLINE);
  drawing.add(PageRect(12, 12, 106, 166), 6, CHARCOAL, THIN);
  drawing.addKnobs(PageRect(25, 24, 80, 80), 0, 1, GREY);
  drawing.add(PageRect(47, 46, 36, 36), 18, INK, 0);
  drawing.addKnobs(PageRect(45, 122, 40, 40), 0, 1, GREY);
  drawing.addLamp(PagePoint(100, 160), 7);
  drawing._soundSource = PagePoint(65, 64);
  return drawing;
}

DeviceDrawing DeviceDrawing::dover(DeviceState state) {
  DeviceDrawing drawing(PageSize(1987, 1054));
  drawing.add(PageRect(390, 740, 1180, 300), 4, GREY, OUTLINE);
  drawing.add(PageRect(260, 95, 1400, 665), 8, METAL, OUTLINE);
  drawing.add(PageRect(280, 190, 690, 540), 4, BLUE, THIN);
  drawing.add(PageRect(970, 190, 670, 540), 4, BLUE, THIN);
  drawing.add(PageRect(248, 60, 1424, 70), 8, METAL, OUTLINE);
  drawing.add(PageRect(1390, 0, 250, 62), 8, METAL, OUTLINE);
  drawing.add(PageRect(1420, 18, 110, 26), 3, CHARCOAL, 0);
  drawing.addOwnLamp(PageRect(1550, 20, 22, 22), 3, GREEN, state == DeviceState::READY);
  drawing.addOwnLamp(PageRect(1582, 20, 22, 22), 3, RED, false);
  drawing.addBoxOfTheSheets();
  drawing.addBoxOfTheBlankPaper();
  return drawing;
}

void DeviceDrawing::addBoxOfTheSheets() {
  add(PageRect(0, 130, 260, 470), 8, METAL, OUTLINE);
  add(PageRect(14, 144, 220, 382), 4, CHARCOAL, 0);
  addLamp(PagePoint(212, 560), 13);
}

void DeviceDrawing::addBoxOfTheBlankPaper() {
  add(PageRect(1660, 440, 327, 614), 6, METAL, OUTLINE);
  add(PageRect(1700, 540, 247, 430), 4, CHARCOAL, 0);
  add(PageRect(1722, 700, 203, 250), 0, KEY, THIN);
  for (int sheet = 0; sheet < 6; sheet++) {
    add(PageRect(1722, 735 + sheet * 34, 203, 2), 0, GREY, 0);
  }
  add(PageRect(1712, 640, 223, 26), 3, PACK, THIN);
  add(PageRect(1752, 660, 26, 66), 3, PACK, THIN);
  add(PageRect(1868, 660, 26, 66), 3, PACK, THIN);
}

DeviceDrawing DeviceDrawing::hyType() {
  DeviceDrawing drawing(PageSize(597, 302));
  drawing.add(PageRect(150, 0, 300, 150), 2, KEY, THIN);
  for (int line = 0; line < 3; line++) {
    drawing.add(PageRect(190, 24 + line * 24, line == 1 ? 170 : 220, 6), 0, GREY, 0);
  }
  drawing.add(PageRect(20, 96, 560, 34), 14, CHARCOAL, OUTLINE);
  drawing.add(PageRect(0, 112, 597, 190), 18, CREAM, OUTLINE);
  drawing.add(PageRect(60, 128, 477, 46), 6, CHARCOAL, THIN);
  drawing.add(PageRect(280, 136, 40, 30), 4, PACK, THIN);
  drawing.add(PageRect(470, 230, 60, 22), 4, CHARCOAL, 0);
  drawing.add(PageRect(540, 232, 18, 18), 3, RED, THIN);
  drawing.addLamp(PagePoint(440, 241), 10);
  return drawing;
}

DeviceDrawing DeviceDrawing::diablo(DeviceState state) {
  DeviceDrawing drawing(PageSize(474, 134));
  drawing.add(PageRect(0, 0, 474, 134), 3, CHARCOAL, OUTLINE);
  drawing.add(PageRect(0, 0, 20, 134), 2, METAL, THIN);
  drawing.add(PageRect(454, 0, 20, 134), 2, METAL, THIN);
  drawing.add(PageRect(20, 0, 434, 9), 0, METAL, THIN);
  drawing.add(PageRect(20, 36, 434, 9), 0, METAL, THIN);
  drawing.add(PageRect(20, 90, 434, 9), 0, METAL, THIN);
  drawing.add(PageRect(34, 62, 406, 4), 2, DrawingColors::LINE, 0);
  drawing.add(PageRect(42, 110, 30, 14), 4, KEY, THIN);
  drawing.add(PageRect(100, 111, 62, 12), 1, DrawingColors::PLATE, THIN);
  drawing.add(PageRect(105, 113, 8, 8), 4, RED, 0);
  drawing.addOwnLamp(PageRect(324, 107, 20, 18), 2, DrawingColors::WHITE, state == DeviceState::EMPTY);
  drawing.addOwnLamp(PageRect(352, 107, 20, 18), 2, YELLOW, state == DeviceState::READY);
  drawing.addOwnLamp(PageRect(380, 107, 20, 18), 2, DrawingColors::ORANGE, false);
  drawing.addOwnLamp(PageRect(408, 107, 20, 18), 2, RED, state != DeviceState::OFF);
  drawing.addLamp(PagePoint(243, 117), 9);
  drawing.addGlass(PageRect(20, 45, 434, 45));
  return drawing;
}

DeviceDrawing DeviceDrawing::tridentT80(DeviceState state) {
  DeviceDrawing drawing(PageSize(452, 267));
  drawing.add(PageRect(0, 0, 452, 267), 6, CHARCOAL, OUTLINE);
  drawing.add(PageRect(8, 8, 436, 42), 3, BLUE, THIN);
  drawing.add(PageRect(16, 64, 420, 192), 5, CREAM, THIN);
  drawing.add(PageRect(28, 76, 396, 168), 3, BLUE, THIN);
  drawing.addButtons(PageRect(50, 18, 20, 20), 24);
  drawing.addOwnLamp(PageRect(310, 18, 20, 20), 1, GREEN, state == DeviceState::READY);
  drawing.add(PageRect(350, 18, 20, 20), 1, INK, THIN);
  drawing.add(PageRect(390, 18, 20, 20), 1, INK, THIN);
  drawing.addLamp(PagePoint(250, 29), 11);
  drawing.addGlass(PageRect(28, 76, 396, 168));
  return drawing;
}

DeviceDrawing DeviceDrawing::tridentT300(DeviceState state) {
  DeviceDrawing drawing(PageSize(507, 914));
  drawing.add(PageRect(26, 870, 455, 44), 2, CHARCOAL, OUTLINE);
  drawing.add(PageRect(6, 120, 495, 760), 6, CREAM, OUTLINE);
  drawing.add(PageRect(0, 0, 507, 124), 14, BLUE, OUTLINE);
  drawing.add(PageRect(30, 150, 447, 300), 4, BLUE, THIN);
  drawing.addButtons(PageRect(56, 80, 26, 26), 34);
  drawing.addOwnLamp(PageRect(214, 80, 26, 26), 1, GREEN, state == DeviceState::READY);
  for (int vent = 0; vent < 8; vent++) {
    drawing.add(PageRect(66, 500 + vent * 40, 375, 14), 0, INK, 0);
  }
  drawing.addLamp(PagePoint(440, 62), 22);
  drawing.addGlass(PageRect(30, 150, 447, 300));
  return drawing;
}

void DeviceDrawing::add(const PageRect& rect, double corner, int color, double edge) {
  _boxes.push_back(DrawnBox(rect, corner, color, edge));
}

void DeviceDrawing::addOwnLamp(const PageRect& rect, double corner, int color, bool isLit) {
  add(rect, corner, isLit ? color : DrawingColors::unlit(color), THIN);
}

void DeviceDrawing::addLamp(const PagePoint& centre, double radius) {
  _lamp = PageRect(centre.x() - radius, centre.y() - radius, 2 * radius, 2 * radius);
}

void DeviceDrawing::addGlass(const PageRect& glass) {
  _glass = glass;
}

void DeviceDrawing::addKnobs(const PageRect& first, double pitch, int count, int color) {
  for (int knob = 0; knob < count; knob++) {
    add(PageRect(first.minX() + knob * pitch, first.minY(), first.width(), first.height()), first.width() / 2, color, THIN);
  }
}

void DeviceDrawing::addButtons(const PageRect& first, double pitch) {
  for (int button = 0; button < 4; button++) {
    add(PageRect(first.minX() + button * pitch, first.minY(), first.width(), first.height()), 1, button < 2 ? KEY : RED, THIN);
  }
}

const PageSize& DeviceDrawing::size() const {
  return _size;
}

double DeviceDrawing::heightFor(double width) const {
  return width * _size.height() / _size.width();
}

std::vector<DrawnBox> DeviceDrawing::boxesIn(const PageRect& frame) const {
  const double          scale = frame.width() / _size.width();
  std::vector<DrawnBox> boxes;
  for (const DrawnBox& box : _boxes) {
    const PageRect& rect = box.rect();
    boxes.push_back(DrawnBox(PageRect(frame.minX() + rect.minX() * scale, frame.minY() + rect.minY() * scale, rect.width() * scale, rect.height() * scale), box.corner() * scale, box.color(), box.edge()));
  }
  return boxes;
}

PageRect DeviceDrawing::lampIn(const PageRect& frame) const {
  const double scale = frame.width() / _size.width();
  const double side  = std::max(LEAST_LAMP, _lamp.width() * scale);
  return PageRect(frame.minX() + _lamp.midX() * scale - side / 2, frame.minY() + _lamp.midY() * scale - side / 2, side, side);
}

PageRect DeviceDrawing::glassIn(const PageRect& frame) const {
  const double scale = frame.width() / _size.width();
  return PageRect(frame.minX() + _glass.minX() * scale, frame.minY() + _glass.minY() * scale, _glass.width() * scale, _glass.height() * scale);
}

PagePoint DeviceDrawing::soundSourceIn(const PageRect& frame) const {
  const double scale = frame.width() / _size.width();
  return PagePoint(frame.minX() + _soundSource.x() * scale, frame.minY() + _soundSource.y() * scale);
}
