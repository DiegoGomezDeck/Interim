#include "RoomStage.hpp"

#include "SharedConversions.hpp"
#include "room/AloneArrangement.hpp"
#include "room/AltoLights.hpp"
#include "room/DeviceDrawing.hpp"
#include "room/DeviceRack.hpp"
#include "room/DrawnShadows.hpp"
#include "room/DriveUnderTheDesk.hpp"
#include "room/FocusArrangement.hpp"
#include "room/OverviewArrangement.hpp"
#include "room/PanelButton.hpp"
#include "screen/AntialiasedScaling.hpp"
#include "screen/PixelPerfectScaling.hpp"

#include <algorithm>
#include <stdexcept>


static const AntialiasedScaling  FILLING;
static const PixelPerfectScaling WHOLE;
static const PageRect            NO_PAGE(0, 0, 0, 0);
static const int                 APART    = 1;
static const int                 TOGETHER = -1;
static const AltoDevice          DOVER(DeviceKind::DOVER, "Dover");

RoomStage::RoomStage(MachineFocus* focus, int machines, const PageSize& alto) :
  _focus(focus),
  _machines(machines),
  _page(NO_PAGE, alto, 1),
  _window(_page),
  _stop(machines == 1 ? RoomStop::FILL : RoomStop::OVERVIEW),
  _stopBeforeAlone(_stop),
  _focused(0),
  _hasPanelButton(false),
  _wiring(RoomWiring::none()),
  _showsWiring(true),
  _portrait(AltoPortrait::SCREEN),
  _power()
{
  for (int machine = 0; machine < machines; machine++) {
    _power.push_back(true);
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

bool RoomStage::isWiringShown() const {
  return isWired() && _showsWiring;
}

RoomWiring RoomStage::roomiestWiring() const {
  if (_portrait != AltoPortrait::SCREEN) {
    return _wiring.withDrawnDevices();
  }
  const RoomWiring beside = _wiring.withDevicesBeside();
  return hasSpaceFor(_wiring) || zoomWith(_wiring) >= zoomWith(beside) ? _wiring : beside;
}

double RoomStage::zoomWith(const RoomWiring& wiring) const {
  return placementWith(wiring, isRoomOfOne() ? RoomStop::FILL : RoomStop::OVERVIEW).zoom();
}

bool RoomStage::hasSpaceFor(const RoomWiring& wiring) const {
  const double wired = zoomWith(wiring);
  const double plain = zoomWith(RoomWiring::none());
  return wired >= LEAST_WIRED_SIZE * plain && (_page.hasWholePixelsAt(wired) || !_page.hasWholePixelsAt(plain));
}

bool RoomStage::isWired() const {
  return !_wiring.isEmpty();
}

void RoomStage::showWiring(bool shown) {
  _showsWiring = shown;
}

void RoomStage::showPower(int machine, bool isOn) {
  _power[SharedConversions::toIndex(machine)] = isOn;
}

DeviceState RoomStage::stateOfTheDevicesOf(int machine) const {
  return _power[SharedConversions::toIndex(machine)] ? DeviceState::READY : DeviceState::OFF;
}

DeviceState RoomStage::stateOfTheFirstDriveOf(int machine) const {
  const DeviceState state = stateOfTheDevicesOf(machine);
  return state == DeviceState::READY && !_wiring.hasFirstPack(machine) ? DeviceState::EMPTY : state;
}

void RoomStage::drawAltosAs(AltoPortrait portrait) {
  _portrait = portrait;
}

void RoomStage::choosePortrait(AltoPortrait portrait) {
  drawAltosAs(portrait);
  if (portrait != AltoPortrait::SCREEN && !showsTheWholeRoom(_stop)) {
    stopAt(isRoomOfOne() ? _stopBeforeAlone : RoomStop::OVERVIEW);
  }
}

AltoDrawing RoomStage::drawingAt(RoomStop stop) const {
  return AltoDrawing::of(showsTheHardware(stop) ? _portrait : AltoPortrait::SCREEN, _page.alto(), false);
}

bool RoomStage::drawsAltosAt(RoomStop stop) const {
  return showsTheHardware(stop) && _portrait != AltoPortrait::SCREEN;
}

bool RoomStage::hasNamesOnTheMonitors() const {
  return drawsAltosAt(_stop);
}

bool RoomStage::isInTheCabinet(const AltoDevice& device) const {
  return _portrait == AltoPortrait::WHOLE && device.kind() == DeviceKind::SECOND_DIABLO;
}

std::vector<AltoDevice> RoomStage::devicesDrawnWith(int machine, bool isInTheirCabinet) const {
  std::vector<AltoDevice> devices;
  if (_wiring.isEmpty()) {
    return devices;
  }
  for (const AltoDevice& device : _wiring.devicesOf(machine)) {
    if (device.fitsOnARack() && !isOnTheFloor(device) && isInTheCabinet(device) == isInTheirCabinet) {
      devices.push_back(device);
    }
  }
  return devices;
}

std::vector<AltoDevice> RoomStage::devicesInTheCabinetOf(int machine) const {
  return devicesDrawnWith(machine, true);
}

std::vector<AltoDevice> RoomStage::devicesOnTheRackOf(int machine) const {
  return devicesDrawnWith(machine, false);
}

std::vector<AltoDevice> RoomStage::firstDrivesDrawnIn(AltoPortrait portrait, const RoomWiring& wiring, int machine) const {
  std::vector<AltoDevice> devices;
  if (_portrait != portrait || !wiring.hasDrawnDevices()) {
    return devices;
  }
  for (const AltoDevice& device : wiring.devicesOf(machine)) {
    if (device.isOfEveryAlto()) {
      devices.push_back(device);
    }
  }
  return devices;
}

bool RoomStage::isOnTheFloor(const AltoDevice& device) const {
  return _portrait == AltoPortrait::WHOLE && device.kind() == DeviceKind::TRIDENT_T300;
}

std::vector<AltoDevice> RoomStage::devicesOnTheFloorOf(const RoomWiring& wiring, int machine) const {
  std::vector<AltoDevice> devices;
  if (!wiring.hasDrawnDevices()) {
    return devices;
  }
  for (const AltoDevice& device : wiring.devicesOf(machine)) {
    if (isOnTheFloor(device)) {
      devices.push_back(device);
    }
  }
  return devices;
}

bool RoomStage::hasDevicesOnTheFloor(const RoomWiring& wiring) const {
  for (int machine = 0; machine < wiring.machines(); machine++) {
    if (!devicesOnTheFloorOf(wiring, machine).empty()) {
      return true;
    }
  }
  return false;
}

bool RoomStage::hasDover(const RoomWiring& wiring, int machine) {
  return wiring.hasDrawnDevices() && wiring.hasDover(machine);
}

bool RoomStage::hasDrawnDover(const RoomWiring& wiring) {
  for (int machine = 0; machine < wiring.machines(); machine++) {
    if (hasDover(wiring, machine)) {
      return true;
    }
  }
  return false;
}

DoverPlace RoomStage::doverPlaceOf(const AltoFrames& alto) const {
  return DoverPlace(alto, _portrait);
}

void RoomStage::addWithShadows(const std::vector<DrawnBox>& pieces, const AltoFrames& alto, std::vector<DrawnBox>* boxes) {
  const std::vector<DrawnBox> shadows = DrawnShadows::of(pieces, AltoDrawing::unitOf(alto));
  boxes->insert(boxes->end(), shadows.begin(), shadows.end());
  boxes->insert(boxes->end(), pieces.begin(), pieces.end());
}

std::vector<DrawnBox> RoomStage::drawing() const {
  std::vector<DrawnBox> boxes;
  if (!drawsAltosAt(_stop)) {
    return boxes;
  }
  const ScreenPlacement placed  = placement();
  const RoomWiring      wiring  = wiringAt(_stop);
  const bool            isWired = wiring.hasDrawnDevices();
  for (int machine : placed.machines()) {
    if (hasDover(wiring, machine)) {
      addWithShadows(doverPlaceOf(placed.framesOf(machine)).boxes(stateOfTheDevicesOf(machine)), placed.framesOf(machine), &boxes);
    }
    if (!devicesOnTheFloorOf(wiring, machine).empty()) {
      addWithShadows(TridentPlace(placed.framesOf(machine)).boxes(stateOfTheDevicesOf(machine)), placed.framesOf(machine), &boxes);
    }
  }
  for (int machine : placed.machines()) {
    const AltoFrames&           frames = placed.framesOf(machine);
    std::vector<DrawnBox>       pieces = AltoDrawing::of(_portrait, _page.alto(), isWired && !devicesInTheCabinetOf(machine).empty(), stateOfTheFirstDriveOf(machine)).boxesIn(frames.body());
    const std::vector<DrawnBox> rack   = DeviceRack(frames.monitor(), isWired ? devicesOnTheRackOf(machine) : std::vector<AltoDevice>(), _page.rect()).boxes(stateOfTheDevicesOf(machine));
    pieces.insert(pieces.end(), rack.begin(), rack.end());
    addWithShadows(pieces, frames, &boxes);
  }
  return boxes;
}

std::vector<DrawnDevice> RoomStage::drawnDevicesOf(const RoomWiring& wiring, const AltoFrames& frames, int machine) const {
  std::vector<DrawnDevice> devices = DeviceRack(frames.monitor(), devicesOnTheRackOf(machine), _page.rect()).devices();
  for (const AltoDevice& device : devicesOnTheFloorOf(wiring, machine)) {
    devices.push_back(TridentPlace(frames).drawn(device));
  }
  for (const AltoDevice& device : firstDrivesDrawnIn(AltoPortrait::WHOLE, wiring, machine)) {
    devices.push_back(DrawnDevice::namedInside(device, AltoDrawing::firstDriveIn(frames.base(), !devicesInTheCabinetOf(machine).empty())));
  }
  for (const AltoDevice& device : devicesInTheCabinetOf(machine)) {
    devices.push_back(DrawnDevice::namedInside(device, AltoDrawing::secondDriveIn(frames.base())));
  }
  for (const AltoDevice& device : firstDrivesDrawnIn(AltoPortrait::WITH_KEYBOARD, wiring, machine)) {
    devices.push_back(DriveUnderTheDesk(frames, device).drawn());
  }
  if (hasDover(wiring, machine)) {
    devices.push_back(doverPlaceOf(frames).drawn(DOVER));
  }
  return devices;
}

std::vector<DrawnDevice> RoomStage::drawnDevices() const {
  std::vector<DrawnDevice> devices;
  const RoomWiring         wiring = wiringAt(_stop);
  if (!drawsAltosAt(_stop) || !wiring.hasDrawnDevices()) {
    return devices;
  }
  const ScreenPlacement placed = placement();
  for (int machine : placed.machines()) {
    const std::vector<DrawnDevice> ofIt = drawnDevicesOf(wiring, placed.framesOf(machine), machine);
    devices.insert(devices.end(), ofIt.begin(), ofIt.end());
  }
  return devices;
}

std::vector<DeviceLight> RoomStage::lights() const {
  const RoomSchematic      drawn  = schematic();
  std::vector<DeviceLight> lights = drawsAltosAt(_stop) ? lightsOfTheDrawing() : drawn.lights();
  for (const DeviceLight& light : drawn.transceiverLights()) {
    lights.push_back(light);
  }
  return lights;
}

std::vector<PageRect> RoomStage::coversOfTheWaves() const {
  std::vector<PageRect> covers;
  const ScreenPlacement placed = placement();
  for (int machine : placed.machines()) {
    covers.push_back(placed.framesOf(machine).monitor());
  }
  for (const DrawnDevice& device : drawnDevices()) {
    if (device.device().fitsOnARack()) {
      covers.push_back(device.frame());
    }
    covers.push_back(device.name());
  }
  return covers;
}

void RoomStage::addLightOf(const AltoDevice& device, int machine, const PageRect& frame, const std::vector<PageRect>& covers, std::vector<DeviceLight>* lights) {
  const int           light   = AltoLights::indexOf(device);
  const DeviceDrawing drawing = DeviceDrawing::of(device.kind());
  if (AltoLights::isSound(light)) {
    lights->push_back(DeviceLight(machine, light, drawing.lampIn(frame), SoundWaves(frame, drawing.soundSourceIn(frame), covers)));
  }
  else if (light != AltoLights::NONE) {
    lights->push_back(DeviceLight(machine, light, drawing.lampIn(frame)));
  }
}

std::vector<DeviceLight> RoomStage::lightsOfTheDrawing() const {
  std::vector<DeviceLight>    lights;
  const RoomWiring            wiring  = wiringAt(_stop);
  const bool                  isWired = wiring.hasDrawnDevices();
  const std::vector<PageRect> covers  = coversOfTheWaves();
  const ScreenPlacement       placed  = placement();
  for (int machine : placed.machines()) {
    const AltoFrames&             frames  = placed.framesOf(machine);
    const std::vector<AltoDevice> cabinet = isWired ? devicesInTheCabinetOf(machine) : std::vector<AltoDevice>();
    if (_portrait == AltoPortrait::WHOLE) {
      lights.push_back(DeviceLight(machine, AltoLights::FIRST_DIABLO, DeviceDrawing::of(DeviceKind::SECOND_DIABLO).lampIn(AltoDrawing::firstDriveIn(frames.base(), !cabinet.empty()))));
    }
    for (const AltoDevice& device : firstDrivesDrawnIn(AltoPortrait::WITH_KEYBOARD, wiring, machine)) {
      lights.push_back(DeviceLight(machine, AltoLights::indexOf(device), DriveUnderTheDesk(frames, device).lamp()));
    }
    for (const AltoDevice& device : cabinet) {
      addLightOf(device, machine, AltoDrawing::secondDriveIn(frames.base()), covers, &lights);
    }
    for (const AltoDevice& device : devicesOnTheFloorOf(wiring, machine)) {
      addLightOf(device, machine, TridentPlace(frames).frame(), covers, &lights);
    }
    if (hasDover(wiring, machine)) {
      addLightOf(DOVER, machine, doverPlaceOf(frames).frame(), covers, &lights);
    }
    for (const DrawnDevice& device : DeviceRack(frames.monitor(), isWired ? devicesOnTheRackOf(machine) : std::vector<AltoDevice>(), _page.rect()).devices()) {
      addLightOf(device.device(), machine, device.frame(), covers, &lights);
    }
  }
  return lights;
}

bool RoomStage::showsTheHardware(RoomStop stop) {
  return stop != RoomStop::ALONE;
}

bool RoomStage::showsTheWholeRoom(RoomStop stop) const {
  return stop == RoomStop::OVERVIEW || (isRoomOfOne() && stop != RoomStop::ALONE);
}

RoomWiring RoomStage::wiringAt(RoomStop stop) const {
  return showsTheHardware(stop) && isWiringShown() ? roomiestWiring() : RoomWiring::none();
}

RoomSchematic RoomStage::schematic() const {
  return schematicOf(wiringAt(_stop), placement(), _stop);
}

RoomSchematic RoomStage::schematicOf(const RoomWiring& wiring, const ScreenPlacement& placement, RoomStop stop) const {
  return RoomSchematic(pageAt(stop).rect(), placement, wiring);
}

bool RoomStage::reachesThePanelButton(const RoomWiring& wiring, const ScreenPlacement& placement, RoomStop stop) const {
  const PageRect button = PanelButton(pageAt(stop).rect()).frame();
  return placement.reaches(button) || schematicOf(wiring, placement, stop).reaches(button);
}

PageRect RoomStage::panelButton() const {
  return PanelButton(pageAt(_stop).rect()).frame();
}

AltoPage RoomStage::pageAt(RoomStop stop) const {
  if (drawsAltosAt(stop)) {
    return _page.withTitleBars(TitleBars::onTheMonitors());
  }
  return stop == RoomStop::ALONE ? _window : _page;
}

ScreenPlacement RoomStage::placement() const {
  return placementAt(_stop);
}

ScreenPlacement RoomStage::placementAt(RoomStop stop) const {
  return placementWith(wiringAt(stop), stop);
}

std::vector<AltoGroup> RoomStage::groupsWith(const RoomWiring& wiring, const PageSize& alto, bool hasDoversUnder, bool spreads) const {
  std::vector<AltoGroup> groups;
  for (int machine = 0; machine < _machines; machine++) {
    const bool     hasTrident  = !devicesOnTheFloorOf(wiring, machine).empty();
    const PageSize withDevices = hasTrident ? TridentPlace::sizeWithPartOf(alto) : alto;
    if (!hasDover(wiring, machine)) {
      groups.push_back(hasTrident ? TridentPlace::beside(alto) : AltoGroup::of(alto));
    }
    else if (hasDoversUnder) {
      groups.push_back(DoverPlace::under(alto, withDevices));
    }
    else {
      groups.push_back(DoverPlace::behind(alto, withDevices, _portrait));
    }
  }
  return spreads ? groups : AltoGroup::withoutSpreading(groups);
}

ScreenPlacement RoomStage::placementWith(const RoomWiring& wiring, RoomStop stop) const {
  const ScreenPlacement kept = placementWithDovers(wiring, stop, false);
  if (!hasDevicesOnTheFloor(wiring) && !hasDrawnDover(wiring)) {
    return kept;
  }
  const ScreenPlacement spread = placementWithDovers(wiring, stop, true);
  return kept.isLargerThan(spread) ? kept : spread;
}

ScreenPlacement RoomStage::placementWithDovers(const RoomWiring& wiring, RoomStop stop, bool spreads) const {
  const PageSize        alto   = drawingAt(stop).size();
  const ScreenPlacement behind = placementOf(groupsWith(wiring, alto, false, spreads), wiring, stop);
  if (!hasDrawnDover(wiring)) {
    return behind;
  }
  const ScreenPlacement under = placementOf(groupsWith(wiring, alto, true, spreads), wiring, stop);
  return behind.isLargerThan(under) ? behind : under;
}

ScreenPlacement RoomStage::placementOf(const std::vector<AltoGroup>& groups, const RoomWiring& wiring, RoomStop stop) const {
  const RowLanes        lanes   = wiring.lanes();
  const AltoDrawing     drawing = drawingAt(stop);
  const AltoPage        page    = pageAt(stop).withAlto(drawing.size());
  const PanelButton     button  = PanelButton(page.rect());
  const ScreenPlacement whole   = drawing.drawnIn(pageAt(stop), placementIn(page, groups, lanes, stop));
  if (!_hasPanelButton || !reachesThePanelButton(wiring, whole, stop)) {
    return whole;
  }
  const ScreenPlacement above  = drawing.drawnIn(pageAt(stop), placementIn(page.withRect(button.pageAbove()), groups, lanes, stop));
  const ScreenPlacement beside = drawing.drawnIn(pageAt(stop), placementIn(page.withRect(button.pageBeside()), groups, lanes, stop));
  return beside.isLargerThan(above) ? beside : above;
}

ScreenPlacement RoomStage::placementIn(const AltoPage& page, const std::vector<AltoGroup>& groups, const RowLanes& lanes, RoomStop stop) const {
  const bool isOneInAGroup = isRoomOfOne() && (groups.front().isLargerThan(page.alto()) || groups.front().spreads());
  switch (stop) {
    case RoomStop::OVERVIEW:
      return OverviewArrangement(page, groups, lanes, FILLING).placement();
    case RoomStop::WHOLE_PIXELS:
      if (isOneInAGroup) {
        return OverviewArrangement(page, groups, lanes, WHOLE).placement();
      }
      return FocusArrangement(page, groups, _focused.value(), lanes, scalingAtWholePixels(page, groups, lanes)).placement();
    case RoomStop::FILL:
      if (isOneInAGroup) {
        return OverviewArrangement(page, groups, lanes, FILLING).placement();
      }
      return FocusArrangement(page, groups, _focused.value(), lanes, FILLING).placement();
    case RoomStop::ALONE:
      return AloneArrangement(page, _focused.value()).placement();
  }
  throw std::logic_error("unknown stop of the room");
}

bool RoomStage::growsAtWholePixels(const AltoPage& page, const std::vector<AltoGroup>& groups, const RowLanes& lanes) const {
  return isRoomOfOne() || FocusArrangement(page, groups, _focused.value(), lanes, WHOLE).placement().zoom() >= LEAST_FOCUS_GROWTH * OverviewArrangement(page, groups, lanes, FILLING).placement().zoom();
}

const ScreenScaling& RoomStage::scalingAtWholePixels(const AltoPage& page, const std::vector<AltoGroup>& groups, const RowLanes& lanes) const {
  if (growsAtWholePixels(page, groups, lanes)) {
    return WHOLE;
  }
  return FILLING;
}

PageRect RoomStage::cardOf(int machine, const PageSize& card) const {
  const PageRect  frame = placement().framesOf(machine).monitor();
  const PageRect  page  = pageAt(_stop).rect();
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
  return hasMachine(machine) && moveFocus(machine);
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
    if (!placementAt(static_cast<RoomStop>(stop)).hasTheScreensOf(shown)) {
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
}

bool RoomStage::isTheLargest(int machine) const {
  return machine == _focused && _stop != RoomStop::OVERVIEW;
}

bool RoomStage::canEnlarge() const {
  return _stop != RoomStop::ALONE;
}

bool RoomStage::canReduce(int machine) const {
  return isTheLargest(machine) && (_stop == RoomStop::ALONE || !isRoomOfOne());
}

void RoomStage::enlarge(int machine) {
  if (!hasMachine(machine) || !canEnlarge()) {
    return;
  }
  const bool     wasTheLargest = isTheLargest(machine);
  const RoomStop before        = _stop;
  const double   width         = placement().frameOf(machine).width();
  moveFocus(machine);
  if (!wasTheLargest) {
    stopAt(RoomStop::FILL);
  }
  if (wasTheLargest || placement().frameOf(machine).width() <= width) {
    stopAt(before);
    stopAt(RoomStop::ALONE);
  }
}

void RoomStage::reduce() {
  stopAt(_stop == RoomStop::ALONE ? _stopBeforeAlone : RoomStop::OVERVIEW);
}

std::optional<int> RoomStage::focused() const {
  return _focused;
}

std::vector<PrintedSheets> RoomStage::printedSheets() const {
  if (!drawsAltosAt(_stop)) {
    return schematic().printedSheets();
  }
  std::vector<PrintedSheets> sheets;
  const RoomWiring           wiring = wiringAt(_stop);
  if (!wiring.hasDrawnDevices()) {
    return sheets;
  }
  const ScreenPlacement placed = placement();
  for (int machine : placed.machines()) {
    const AltoFrames& frames = placed.framesOf(machine);
    for (const DrawnDevice& device : drawnDevicesOf(wiring, frames, machine)) {
      if (wiring.countsSheetsOn(device.device(), machine)) {
        sheets.push_back(hasDover(wiring, machine) ? PrintedSheets::ofADover(machine, doverPlaceOf(frames).frame()) : PrintedSheets::ofAHyType(machine, device.frame()));
      }
    }
  }
  return sheets;
}

std::vector<TypingPlace> RoomStage::typingPlaces() const {
  std::vector<TypingPlace> places;
  if (!drawsAltosAt(_stop) || !wiringAt(_stop).hasDrawnDevices()) {
    return places;
  }
  const ScreenPlacement placed = placement();
  for (int machine : placed.machines()) {
    const PageRect& monitor = placed.framesOf(machine).monitor();
    double          ceiling = monitor.minY();
    for (const DrawnDevice& device : DeviceRack(monitor, devicesOnTheRackOf(machine), _page.rect()).devices()) {
      if (device.device().kind() == DeviceKind::HYTYPE) {
        places.push_back(TypingPlace(machine, device.frame(), ceiling));
      }
      ceiling = device.name().maxY();
    }
  }
  return places;
}

std::vector<HelpPlace> RoomStage::helpPlacesOfTheDevices() const {
  std::vector<HelpPlace> places;
  const RoomWiring       wiring = wiringAt(_stop);
  if (!drawsAltosAt(_stop) || !wiring.hasDrawnDevices()) {
    return places;
  }
  const ScreenPlacement placed = placement();
  for (int machine : placed.machines()) {
    for (const DrawnDevice& device : drawnDevicesOf(wiring, placed.framesOf(machine), machine)) {
      if (device.device().fitsOnARack()) {
        places.push_back(HelpPlace::deviceAt(device.device(), machine, device.withItsName()));
      }
    }
  }
  return places;
}

std::vector<HelpPlace> RoomStage::helpPlacesOfTheAltos() const {
  std::vector<HelpPlace> places;
  if (!drawsAltosAt(_stop)) {
    return places;
  }
  const RoomWiring      wiring = wiringAt(_stop);
  const ScreenPlacement placed = placement();
  for (int machine : placed.machines()) {
    const AltoFrames& frames = placed.framesOf(machine);
    if (hasDover(wiring, machine)) {
      places.push_back(HelpPlace::deviceAt(DOVER, machine, doverPlaceOf(frames).besideTheAlto()));
    }
    if (_portrait == AltoPortrait::WHOLE) {
      places.push_back(HelpPlace::deviceAt(_wiring.firstDriveOf(machine), machine, AltoDrawing::firstDriveIn(frames.base(), wiring.hasDrawnDevices() && !devicesInTheCabinetOf(machine).empty())));
    }
    for (const AltoDevice& device : firstDrivesDrawnIn(AltoPortrait::WITH_KEYBOARD, wiring, machine)) {
      places.push_back(HelpPlace::driveUnderTheDesk(DriveUnderTheDesk(frames, device).drawn(), frames.body()));
    }
    places.push_back(HelpPlace::mouseIn(frames.body()));
    places.push_back(HelpPlace::keyboardIn(frames.body()));
  }
  return places;
}

std::vector<HelpPlace> RoomStage::helpPlaces() const {
  std::vector<HelpPlace>       places    = schematic().helpPlaces();
  const std::vector<HelpPlace> ofDevices = helpPlacesOfTheDevices();
  const std::vector<HelpPlace> ofAltos   = helpPlacesOfTheAltos();
  places.insert(places.end(), ofDevices.begin(), ofDevices.end());
  places.insert(places.end(), ofAltos.begin(), ofAltos.end());
  return places;
}
