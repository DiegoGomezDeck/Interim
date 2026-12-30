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

static const double   SCREEN_WIDTH    = 210;
static const double   BASE_WIDTH      = 470;
static const double   KEYBOARD_WIDTH  = 440;
static const double   MOUSE_RIGHT     = 554;
static const double   DESK_HEIGHT     = 525;
static const double   WHOLE_HEIGHT    = 891;
static const double   OVERHANG        = 10;
static const PageRect MONITOR(80, 0, 310, 385);
static const PageRect CABINET(0, 501, 490, 390);
static const PageRect CASE(0, 501, 490, 356);
static const PageRect PLATFORM(0, 855, 490, 14);
static const PageRect WHEEL(28, 867, 34, 24);
static const PageRect ONLY_DRIVE(8, 531, 474, 134);
static const PageRect SECOND_DRIVE(8, 527, 474, 134);
static const PageRect LOWER_DRIVE(8, 667, 474, 134);
static const double   VENT_GAP        = 16;
static const double   VENT_PITCH      = 15.5;
static const double   SLOT_PITCH      = 65;
static const int      SLOTS           = 6;
static const double   KEY_PITCH       = KEYBOARD_WIDTH / 19;
static const double   KEYBOARD_CORNER = 7;

AltoDrawing::AltoDrawing(const AltoFrames& frames, double unit) :
  _frames(frames),
  _unit(unit),
  _boxes()
{
}

AltoDrawing AltoDrawing::of(AltoPortrait portrait, const PageSize& alto, bool hasSecondDrive) {
  switch (portrait) {
    case AltoPortrait::SCREEN:
      return AltoDrawing(AltoFrames::ofTheScreen(PageRect(PagePoint(0, 0), alto)), 1);
    case AltoPortrait::WITH_KEYBOARD:
      return withKeyboard(alto);
    case AltoPortrait::WHOLE:
      return whole(alto, hasSecondDrive);
  }
  return AltoDrawing(AltoFrames::ofTheScreen(PageRect(PagePoint(0, 0), alto)), 1);
}

AltoDrawing AltoDrawing::withKeyboard(const PageSize& alto) {
  const PageRect base(0, 391, BASE_WIDTH, DESK_HEIGHT - 391);
  AltoDrawing    drawing(framesOf(alto, 0, base, MONITOR, DESK_HEIGHT), alto.width() / SCREEN_WIDTH);
  drawing.addDesk(0);
  return drawing;
}

AltoDrawing AltoDrawing::whole(const PageSize& alto, bool hasSecondDrive) {
  AltoDrawing drawing(framesOf(alto, OVERHANG, CABINET, CABINET, WHOLE_HEIGHT), alto.width() / SCREEN_WIDTH);
  drawing.addCabinet(hasSecondDrive);
  drawing.addShadowOfTheKeyboard(OVERHANG);
  drawing.addDesk(OVERHANG);
  return drawing;
}

AltoFrames AltoDrawing::framesOf(const PageSize& alto, double left, const PageRect& base, const PageRect& side, double height) {
  const double   unit = alto.width() / SCREEN_WIDTH;
  const PageRect body(0, 0, left + MOUSE_RIGHT, height);
  const PageRect monitor(left + MONITOR.minX(), 0, MONITOR.width(), MONITOR.height());
  const PageRect screen((left + 130) * unit, 45 * unit, alto.width(), alto.height());
  return AltoFrames(scaled(body, unit), scaled(monitor, unit), scaled(base, unit), scaled(side, unit), screen);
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

void AltoDrawing::addCabinet(bool hasSecondDrive) {
  addWheel(WHEEL);
  addWheel(PageRect(CABINET.maxX() - WHEEL.minX() - WHEEL.width(), WHEEL.minY(), WHEEL.width(), WHEEL.height()));
  add(PLATFORM, 3, CREAM, OUTLINE);
  add(CASE, 4, CREAM, OUTLINE);
  if (hasSecondDrive) {
    addDrive(SECOND_DRIVE);
    addDrive(LOWER_DRIVE);
    addVents(LOWER_DRIVE.maxY() + VENT_GAP);
    return;
  }
  addDrive(ONLY_DRIVE);
  addVents(ONLY_DRIVE.maxY() + VENT_GAP);
}

void AltoDrawing::addWheel(const PageRect& wheel) {
  add(wheel, 12, DrawingColors::RIM, THIN);
}

void AltoDrawing::addDrive(const PageRect& front) {
  for (const DrawnBox& box : DeviceDrawing::of(DeviceKind::SECOND_DIABLO).boxesIn(front)) {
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

PageRect AltoDrawing::secondDriveIn(const PageRect& cabinet) {
  const double scale = cabinet.width() / CABINET.width();
  return PageRect(cabinet.minX() + (SECOND_DRIVE.minX() - CABINET.minX()) * scale, cabinet.minY() + (SECOND_DRIVE.minY() - CABINET.minY()) * scale, SECOND_DRIVE.width() * scale, SECOND_DRIVE.height() * scale);
}

void AltoDrawing::addDesk(double left) {
  addBaseOfTheMonitor(left);
  addMouse(left);
  add(keyboardAt(left), KEYBOARD_CORNER, CREAM, OUTLINE);
  addKeys(left + (BASE_WIDTH - KEYBOARD_WIDTH) / 2);
  addMonitor(left);
}

void AltoDrawing::addBaseOfTheMonitor(double left) {
  add(PageRect(left, 322, BASE_WIDTH, 170), 6, CREAM, OUTLINE);
  add(PageRect(left + 15, 378, KEYBOARD_WIDTH, 40), 3, CHARCOAL, 0);
  add(PageRect(left + 175, 378, 120, 9), 0, INK, 0);
}

PageRect AltoDrawing::keyboardAt(double left) {
  return PageRect(left + (BASE_WIDTH - KEYBOARD_WIDTH) / 2, 391, KEYBOARD_WIDTH, DESK_HEIGHT - 391);
}

void AltoDrawing::addShadowOfTheKeyboard(double left) {
  _boxes.push_back(DrawnBox::shadowOf(scaled(keyboardAt(left), _unit), KEYBOARD_CORNER * _unit, BoxShadow(_unit)));
}

void AltoDrawing::addKeys(double left) {
  const double top = 405;
  for (int row = 0; row < 4; row++) {
    const int    keys     = 15 - row;
    const int    darkOnes = row == 0 ? 1 : 2;
    const double first    = left + KEY_PITCH * (2 + row / 2.0);
    for (int key = 0; key < keys; key++) {
      const bool isDark = key == 0 || key >= keys - darkOnes;
      add(PageRect(first + key * KEY_PITCH, top + row * KEY_PITCH, KEY_PITCH * 0.86, KEY_PITCH * 0.82), 1, isDark ? CHARCOAL : KEY, THIN);
    }
  }
  add(PageRect(left + 5 * KEY_PITCH, top + 4 * KEY_PITCH, 9 * KEY_PITCH, KEY_PITCH * 0.7), 1, KEY, THIN);
}

void AltoDrawing::addMouse(double left) {
  const double mouse = left + MOUSE_RIGHT - 56;
  add(PageRect(left + 450, 417, mouse + 32 - left - 450, 8), 0, DrawingColors::WHITE, 0);
  add(PageRect(mouse + 24, 417, 8, 27), 0, DrawingColors::WHITE, 0);
  add(PageRect(left + 450, 419, mouse + 30 - left - 450, 4), 0, INK, 0);
  add(PageRect(mouse + 26, 419, 4, 25), 0, INK, 0);
  add(PageRect(mouse, 439, 56, 78), 6, CREAM, OUTLINE);
  for (int button = 0; button < 3; button++) {
    add(PageRect(mouse + 6 + button * 15.5, 446, 13, 30), 1.5, CHARCOAL, 0);
  }
}

void AltoDrawing::addMonitor(double left) {
  add(PageRect(left + MONITOR.minX(), MONITOR.minY(), MONITOR.width(), MONITOR.height()), 22, CREAM, OUTLINE);
  add(PageRect(left + 104, 21, 262, 328), 14, CHARCOAL, OUTLINE);
}

bool AltoDrawing::isEmpty() const {
  return _boxes.empty();
}

PageSize AltoDrawing::size() const {
  return _frames.body().size();
}

ScreenPlacement AltoDrawing::drawnIn(const AltoPage& page, const ScreenPlacement& bodies) const {
  if (isEmpty()) {
    return bodies;
  }
  const double                zoom = bodies.zoom();
  std::map<int, TitledScreen> screens;
  for (const auto& [machine, titled] : bodies.screens()) {
    const PageRect& body   = titled.frames().body();
    const PageRect  screen = placed(_frames.screen(), body, zoom);
    screens.insert({ machine, titled.withFrames(AltoFrames(body, placed(_frames.monitor(), body, zoom), placed(_frames.base(), body, zoom), placed(_frames.side(), body, zoom), page.placed(screen.minX(), screen.minY(), zoom)).withGroup(titled.frames().group())) });
  }
  return ScreenPlacement(screens, zoom);
}

std::vector<DrawnBox> AltoDrawing::boxesIn(const PageRect& body) const {
  const double          zoom = body.width() / _frames.body().width();
  std::vector<DrawnBox> boxes;
  for (const DrawnBox& box : _boxes) {
    boxes.push_back(box.placedIn(placed(box.rect(), body, zoom), zoom));
  }
  return boxes;
}
