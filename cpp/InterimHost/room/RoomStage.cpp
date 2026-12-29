#include "RoomStage.hpp"

#include "room/AloneArrangement.hpp"
#include "room/FocusArrangement.hpp"
#include "room/OverviewArrangement.hpp"
#include "room/PanelButton.hpp"
#include "screen/AntialiasedScaling.hpp"
#include "screen/PixelPerfectScaling.hpp"

#include <algorithm>


static const AntialiasedScaling  FILLING;
static const PixelPerfectScaling WHOLE;
static const PageRect            NO_PAGE(0, 0, 0, 0);
static const int                 APART    = 1;
static const int                 TOGETHER = -1;

RoomStage::RoomStage(MachineFocus* focus, int machines, const PageSize& alto) :
  _focus(focus),
  _machines(machines),
  _page(NO_PAGE, alto, 1),
  _window(_page),
  _stop(machines == 1 ? RoomStop::FILL : RoomStop::OVERVIEW),
  _stopWithFocus(RoomStop::FILL),
  _stopBeforeAlone(_stop),
  _focused(),
  _hasPanelButton(false),
  _wiring(RoomWiring::none()),
  _showsWiring(false)
{
  if (isRoomOfOne()) {
    _focused = 0;
  }
}

bool RoomStage::isRoomOfOne() const {
  return _machines == 1;
}

bool RoomStage::hasMachine(int machine) const {
  return machine >= 0 && machine < _machines;
}

void RoomStage::resize(const PageRect& page, const PageRect& window, double pixelsPerPoint) {
  _page   = AltoPage(page, _page.alto(), pixelsPerPoint).withTitleBars(_page.titleBars());
  _window = AltoPage(window, _page.alto(), pixelsPerPoint).withTitleBars(_page.titleBars());
}

void RoomStage::showTitleBars(bool shown) {
  const TitleBars titleBars = shown ? TitleBars::shown() : TitleBars::hidden();
  _page   = _page.withTitleBars(titleBars);
  _window = _window.withTitleBars(titleBars);
}

void RoomStage::showPanelButton(bool shown) {
  _hasPanelButton = shown;
}

void RoomStage::wire(const RoomWiring& wiring) {
  _wiring = wiring;
}

bool RoomStage::isWired() const {
  return !_wiring.isEmpty();
}

void RoomStage::showWiring(bool shown) {
  _showsWiring = shown;
}

bool RoomStage::showsTheWholeRoom(RoomStop stop) const {
  return stop == RoomStop::OVERVIEW || (isRoomOfOne() && stop != RoomStop::ALONE);
}

RoomWiring RoomStage::wiringAt(RoomStop stop) const {
  return _showsWiring && showsTheWholeRoom(stop) ? _wiring : RoomWiring::none();
}

RoomSchematic RoomStage::schematic() const {
  return schematicOf(placement(), _stop);
}

RoomSchematic RoomStage::schematicOf(const ScreenPlacement& placement, RoomStop stop) const {
  return RoomSchematic(pageAt(stop).rect(), placement, wiringAt(stop));
}

bool RoomStage::reachesThePanelButton(const ScreenPlacement& placement, RoomStop stop) const {
  const PageRect button = PanelButton(pageAt(stop).rect()).frame();
  return placement.reaches(button) || schematicOf(placement, stop).reaches(button);
}

PageRect RoomStage::panelButton() const {
  return PanelButton(pageAt(_stop).rect()).frame();
}

const AltoPage& RoomStage::pageAt(RoomStop stop) const {
  return stop == RoomStop::ALONE ? _window : _page;
}

ScreenPlacement RoomStage::placement() const {
  return placementAt(_stop);
}

ScreenPlacement RoomStage::placementAt(RoomStop stop) const {
  const AltoPage&       page   = pageAt(stop);
  const PanelButton     button = PanelButton(page.rect());
  const ScreenPlacement whole  = placementIn(page, stop);
  if (!_hasPanelButton || !reachesThePanelButton(whole, stop)) {
    return whole;
  }
  const ScreenPlacement above  = placementIn(page.withRect(button.pageAbove()), stop);
  const ScreenPlacement beside = placementIn(page.withRect(button.pageBeside()), stop);
  return beside.isLargerThan(above) ? beside : above;
}

ScreenPlacement RoomStage::placementIn(const AltoPage& page, RoomStop stop) const {
  return arrangementIn(page, stop)->placement();
}

std::unique_ptr<RoomArrangement> RoomStage::arrangementIn(const AltoPage& page, RoomStop stop) const {
  const RowLanes lanes = wiringAt(stop).lanes();
  const AltoPage free  = page.withRect(lanes.between(page.rect()));
  switch (stop) {
    case RoomStop::OVERVIEW:
      return std::make_unique<OverviewArrangement>(page, _machines, lanes);
    case RoomStop::WHOLE_PIXELS:
      return std::make_unique<FocusArrangement>(free, _machines, _focused.value(), growsAtWholePixels(page) ? static_cast<const ScreenScaling&>(WHOLE) : FILLING);
    case RoomStop::FILL:
      return std::make_unique<FocusArrangement>(free, _machines, _focused.value(), FILLING);
    case RoomStop::ALONE:
      return std::make_unique<AloneArrangement>(page, _focused.value());
  }
  return nullptr;
}

bool RoomStage::growsAtWholePixels(const AltoPage& page) const {
  return isRoomOfOne() || FocusArrangement(page, _machines, _focused.value(), WHOLE).placement().zoom() >= LEAST_FOCUS_GROWTH * placementIn(page, RoomStop::OVERVIEW).zoom();
}

PageRect RoomStage::cardOf(int machine, const PageSize& card) const {
  const PageRect  frame = placement().frameOf(machine);
  const PageRect& page  = pageAt(_stop).rect();
  const double    left  = std::max(page.minX(), std::min(frame.minX() + CARD_INSET, page.maxX() - card.width() - CARD_INSET));
  const double    top   = std::max(page.minY(), std::min(frame.minY() + CARD_INSET, page.maxY() - card.height() - CARD_INSET));
  return PageRect(PagePoint(left, top), card);
}

RoomStop RoomStage::stop() const {
  return _stop;
}

bool RoomStage::tap(const PagePoint& point) {
  const std::optional<int> tapped = placement().machineAt(point);
  return tapped.has_value() && focus(*tapped);
}

bool RoomStage::focus(int machine) {
  if (!hasMachine(machine) || !moveFocus(machine)) {
    return false;
  }
  if (_stop == RoomStop::OVERVIEW) {
    stopAt(_stopWithFocus);
  }
  return true;
}

bool RoomStage::moveFocus(int machine) {
  if (machine == _focused) {
    return false;
  }
  _focused = machine;
  _focus->focus(machine);
  return true;
}

bool RoomStage::spread(const PagePoint& point) {
  if (_stop != RoomStop::OVERVIEW) {
    return step(APART);
  }
  const std::optional<int> machine = placement().machineAt(point);
  if (!machine.has_value()) {
    return false;
  }
  moveFocus(*machine);
  stopAt(RoomStop::WHOLE_PIXELS);
  return true;
}

bool RoomStage::pinch() {
  return _stop != RoomStop::OVERVIEW && step(TOGETHER);
}

bool RoomStage::turn(PinchTurn turn, const PagePoint& point) {
  switch (turn) {
    case PinchTurn::NONE:
      return false;
    case PinchTurn::APART:
      return spread(point);
    case PinchTurn::TOGETHER:
      return pinch();
  }
  return false;
}

bool RoomStage::step(int direction) {
  const ScreenPlacement shown = placement();
  for (int stop = static_cast<int>(_stop) + direction; hasStop(stop); stop += direction) {
    if (!(placementAt(static_cast<RoomStop>(stop)) == shown)) {
      stopAt(static_cast<RoomStop>(stop));
      return true;
    }
  }
  return false;
}

bool RoomStage::hasStop(int stop) const {
  const RoomStop first = isRoomOfOne() ? RoomStop::WHOLE_PIXELS : RoomStop::OVERVIEW;
  return stop >= static_cast<int>(first) && stop <= static_cast<int>(RoomStop::ALONE);
}

void RoomStage::stopAt(RoomStop stop) {
  if (stop == RoomStop::OVERVIEW) {
    showOverview();
    return;
  }
  if (stop == RoomStop::ALONE) {
    _stopBeforeAlone = _stop;
  }
  else {
    _stopWithFocus = stop;
  }
  _stop = stop;
}

void RoomStage::toggleAlone(int machine) {
  if (_stop == RoomStop::ALONE) {
    stopAt(_stopBeforeAlone);
    return;
  }
  moveFocus(machine);
  stopAt(RoomStop::ALONE);
}

void RoomStage::showOverview() {
  if (isRoomOfOne()) {
    return;
  }
  _stop = RoomStop::OVERVIEW;
  _focused.reset();
  _focus->overview();
}

std::optional<int> RoomStage::focused() const {
  return _focused;
}
