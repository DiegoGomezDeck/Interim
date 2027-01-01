#include "AltoDrawing.hpp"

#include "room/DeviceDrawing.hpp"
#include "room/DrawingColors.hpp"

#include <map>


static const int    INK      = DrawingColors::INK;
static const int    CREAM    = DrawingColors::CREAM;
static const int    CHARCOAL = DrawingColors::CHARCOAL;
static const int    KEY      = DrawingColors::KEY;
static const double OUTLINE  = 2;
static const double THIN     = 0.5;

static const double    SCREEN_WIDTH = 210;
static const double    WIDTH        = 490;
static const double    DESK_HEIGHT  = 600;
static const double    WHOLE_HEIGHT = 979;
static const PageRect  MONITOR(90, 0, 310, 385);
static const PageRect  BEZEL(114, 21, 262, 328);
static const PagePoint SCREEN(140, 45);
static const PageRect  BASE_OF_THE_MONITOR(10, 322, 470, 170);
static const PageRect  KEYBOARD(25, 391, 440, 134);
static const PageRect  MOUSE(382, 529, 50, 56);
static const PageRect  TOP(0, 430, WIDTH, 163);
static const PageRect  EDGE_OF_THE_TOP(0, 589, WIDTH, 11);
static const PageRect  CABINET(0, 589, WIDTH, 390);
static const PageRect  CASE(0, 589, WIDTH, 356);
static const PageRect  PLATFORM(0, 943, WIDTH, 14);
static const PageRect  WHEEL(28, 955, 34, 24);
static const PageRect  ONLY_DRIVE(8, 619, 474, 134);
static const PageRect  SECOND_DRIVE(8, 615, 474, 134);
static const PageRect  LOWER_DRIVE(8, 755, 474, 134);
static const double    VENT_GAP     = 16;
static const double    VENT_PITCH   = 15.5;
static const double    SLOT_PITCH   = 65;
static const int       SLOTS        = 6;
static const double    KEY_PITCH    = KEYBOARD.width() / 19;
static const double    CABLE        = 4;

AltoDrawing::AltoDrawing(const AltoFrames& frames, double unit) :
  _frames(frames),
  _unit(unit),
  _boxes()
{
}

AltoDrawing AltoDrawing::of(AltoPortrait portrait, const PageSize& alto, bool hasSecondDrive) {
  return of(portrait, alto, hasSecondDrive, DeviceState::READY);
}

AltoDrawing AltoDrawing::of(AltoPortrait portrait, const PageSize& alto, bool hasSecondDrive, DeviceState firstDrive) {
  switch (portrait) {
    case AltoPortrait::SCREEN:
      return AltoDrawing(AltoFrames::ofTheScreen(PageRect(PagePoint(0, 0), alto)), 1);
    case AltoPortrait::WITH_KEYBOARD:
      return withKeyboard(alto);
    case AltoPortrait::WHOLE:
      return whole(alto, hasSecondDrive, firstDrive);
  }
  return AltoDrawing(AltoFrames::ofTheScreen(PageRect(PagePoint(0, 0), alto)), 1);
}

AltoDrawing AltoDrawing::withKeyboard(const PageSize& alto) {
  const PageRect desk(TOP.minX(), TOP.minY(), WIDTH, DESK_HEIGHT - TOP.minY());
  AltoDrawing    drawing(framesOf(alto, desk, MONITOR, DESK_HEIGHT), alto.width() / SCREEN_WIDTH);
  drawing.addTop();
  drawing.add(EDGE_OF_THE_TOP, 2, CREAM, OUTLINE);
  drawing.addDesk();
  return drawing;
}

AltoDrawing AltoDrawing::whole(const PageSize& alto, bool hasSecondDrive, DeviceState firstDrive) {
  AltoDrawing drawing(framesOf(alto, CABINET, CABINET, WHOLE_HEIGHT), alto.width() / SCREEN_WIDTH);
  drawing.addTop();
  drawing.addCabinet(hasSecondDrive, firstDrive);
  drawing.addDesk();
  return drawing;
}

AltoFrames AltoDrawing::framesOf(const PageSize& alto, const PageRect& base, const PageRect& side, double height) {
  const double   unit = alto.width() / SCREEN_WIDTH;
  const PageRect body(0, 0, WIDTH, height);
  const PageRect screen(SCREEN.x() * unit, SCREEN.y() * unit, alto.width(), alto.height());
  return AltoFrames(scaled(body, unit), scaled(MONITOR, unit), scaled(base, unit), scaled(side, unit), screen);
}

PageRect AltoDrawing::scaled(const PageRect& rect, double scale) {
  return PageRect(rect.minX() * scale, rect.minY() * scale, rect.width() * scale, rect.height() * scale);
}

PageRect AltoDrawing::placed(const PageRect& rect, const PageRect& body, double zoom) {
  const PageRect drawn = scaled(rect, zoom);
  return PageRect(body.minX() + drawn.minX(), body.minY() + drawn.minY(), drawn.width(), drawn.height());
}

void AltoDrawing::add(const PageRect& rect, double corner, int color, double edge) {
  _boxes.push_back(DrawnBox(scaled(rect, _unit), corner * _unit, color, edge));
}

void AltoDrawing::addWithItsShadow(const PageRect& rect, double corner) {
  _boxes.push_back(DrawnBox::shadowOf(scaled(rect, _unit), corner * _unit, BoxShadow(_unit)));
  add(rect, corner, CREAM, OUTLINE);
}

void AltoDrawing::addTop() {
  add(TOP, 4, DrawingColors::SHADE, OUTLINE);
}

void AltoDrawing::addCabinet(bool hasSecondDrive, DeviceState firstDrive) {
  addWheel(WHEEL);
  addWheel(PageRect(CABINET.maxX() - WHEEL.minX() - WHEEL.width(), WHEEL.minY(), WHEEL.width(), WHEEL.height()));
  add(PLATFORM, 3, CREAM, OUTLINE);
  add(CASE, 4, CREAM, OUTLINE);
  if (hasSecondDrive) {
    addDrive(SECOND_DRIVE, firstDrive == DeviceState::OFF ? DeviceState::OFF : DeviceState::READY);
    addDrive(LOWER_DRIVE, firstDrive);
    addVents(LOWER_DRIVE.maxY() + VENT_GAP);
    return;
  }
  addDrive(ONLY_DRIVE, firstDrive);
  addVents(ONLY_DRIVE.maxY() + VENT_GAP);
}

void AltoDrawing::addWheel(const PageRect& wheel) {
  add(wheel, 12, DrawingColors::RIM, THIN);
}

void AltoDrawing::addDrive(const PageRect& front, DeviceState state) {
  for (const DrawnBox& box : DeviceDrawing::of(DeviceKind::SECOND_DIABLO, state).boxesIn(front)) {
    add(box.rect(), box.corner(), box.color(), box.edge());
  }
}

void AltoDrawing::addVents(double top) {
  for (double row = top; row + VENT_PITCH <= PLATFORM.minY(); row += VENT_PITCH) {
    for (int slot = 0; slot < SLOTS; slot++) {
      add(PageRect(CABINET.minX() + 55 + slot * SLOT_PITCH, row, 50, 6), 3, INK, 0);
    }
  }
}

double AltoDrawing::unitOf(const AltoFrames& alto) {
  return alto.monitor().width() / MONITOR.width();
}

PageRect AltoDrawing::firstDriveIn(const PageRect& cabinet, bool hasSecondDrive) {
  return driveIn(cabinet, hasSecondDrive ? LOWER_DRIVE : ONLY_DRIVE);
}

PageRect AltoDrawing::secondDriveIn(const PageRect& cabinet) {
  return driveIn(cabinet, SECOND_DRIVE);
}

PageRect AltoDrawing::keyboardIn(const PageRect& body) {
  return placed(KEYBOARD, body, body.width() / WIDTH);
}

PageRect AltoDrawing::mouseIn(const PageRect& body) {
  return placed(MOUSE, body, body.width() / WIDTH);
}

PageRect AltoDrawing::driveIn(const PageRect& cabinet, const PageRect& drive) {
  const double scale = cabinet.width() / CABINET.width();
  return PageRect(cabinet.minX() + (drive.minX() - CABINET.minX()) * scale, cabinet.minY() + (drive.minY() - CABINET.minY()) * scale, drive.width() * scale, drive.height() * scale);
}

void AltoDrawing::addDesk() {
  addBaseOfTheMonitor();
  addWithItsShadow(KEYBOARD, 7);
  addKeys();
  addMouse();
  addWithItsShadow(MONITOR, 22);
  add(BEZEL, 14, CHARCOAL, OUTLINE);
}

void AltoDrawing::addBaseOfTheMonitor() {
  addWithItsShadow(BASE_OF_THE_MONITOR, 6);
  add(PageRect(KEYBOARD.minX(), 378, KEYBOARD.width(), 40), 3, CHARCOAL, 0);
  add(PageRect(185, 378, 120, 9), 0, INK, 0);
}

void AltoDrawing::addKeys() {
  const double top = KEYBOARD.minY() + 14;
  for (int row = 0; row < 4; row++) {
    const int    keys     = 15 - row;
    const int    darkOnes = row == 0 ? 1 : 2;
    const double first    = KEYBOARD.minX() + KEY_PITCH * (2 + row / 2.0);
    for (int key = 0; key < keys; key++) {
      const bool isDark = key == 0 || key >= keys - darkOnes;
      add(PageRect(first + key * KEY_PITCH, top + row * KEY_PITCH, KEY_PITCH * 0.86, KEY_PITCH * 0.82), 1, isDark ? CHARCOAL : KEY, THIN);
    }
  }
  add(PageRect(KEYBOARD.minX() + 5 * KEY_PITCH, top + 4 * KEY_PITCH, 9 * KEY_PITCH, KEY_PITCH * 0.7), 1, KEY, THIN);
}

void AltoDrawing::addMouse() {
  const double plug = 471;
  const double turn = MOUSE.minY() - 2;
  const double tail = MOUSE.midX() - CABLE / 2;
  add(PageRect(plug, 480, CABLE, turn + CABLE - 480), 0, INK, 0);
  add(PageRect(tail, turn, plug - tail, CABLE), 0, INK, 0);
  add(PageRect(tail, turn, CABLE, 8), 0, INK, 0);
  addWithItsShadow(MOUSE, 6);
  for (int button = 0; button < 3; button++) {
    add(PageRect(MOUSE.minX() + 5.5 + button * 13.6, MOUSE.minY() + 5, 11.5, 21), 1.5, CHARCOAL, 0);
  }
}

bool AltoDrawing::isEmpty() const {
  return _boxes.empty();
}

PageSize AltoDrawing::size() const {
  return _frames.body().size();
}

double AltoDrawing::unitIn(const PageRect& body) const {
  return _unit * body.width() / _frames.body().width();
}

PageRect AltoDrawing::screenIn(const PageRect& body) const {
  return placed(_frames.screen(), body, body.width() / _frames.body().width());
}

ScreenPlacement AltoDrawing::drawnIn(const AltoPage& page, const ScreenPlacement& bodies) const {
  if (isEmpty()) {
    return bodies;
  }
  std::map<int, TitledScreen> screens;
  for (const auto& [machine, titled] : bodies.screens()) {
    const PageRect& body   = titled.frames().body();
    const double    zoom   = body.width() / _frames.body().width();
    const PageRect  screen = placed(_frames.screen(), body, zoom);
    screens.insert({ machine, titled.withFrames(AltoFrames(body, placed(_frames.monitor(), body, zoom), placed(_frames.base(), body, zoom), placed(_frames.side(), body, zoom), page.placed(screen.minX(), screen.minY(), zoom)).withGroup(titled.frames().group())) });
  }
  return ScreenPlacement(screens, bodies.zoom());
}

std::vector<DrawnBox> AltoDrawing::boxesIn(const PageRect& body) const {
  const double          zoom = body.width() / _frames.body().width();
  std::vector<DrawnBox> boxes;
  for (const DrawnBox& box : _boxes) {
    boxes.push_back(box.placedIn(placed(box.rect(), body, zoom), zoom));
  }
  return boxes;
}
