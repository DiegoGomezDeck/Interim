#include "RoomSchematic.hpp"

#include "SharedConversions.hpp"
#include "room/AltoLights.hpp"

#include <algorithm>


RoomSchematic::RoomSchematic(const PageRect& page, const ScreenPlacement& placement, const RoomWiring& wiring) :
  _page(page),
  _placement(placement),
  _wiring(wiring)
{
}

double RoomSchematic::cableOver(int machine) const {
  return _placement.topOf(machine) - CABLE_ABOVE - CABLE;
}

std::vector<int> RoomSchematic::machinesOnTheCable() const {
  std::vector<int> machines;
  for (int machine = 0; machine < _wiring.machines(); machine++) {
    if (_wiring.isOnTheCable(machine)) {
      machines.push_back(machine);
    }
  }
  return machines;
}

double RoomSchematic::startOf(int machine) const {
  return std::min(_placement.framesOf(machine).monitor().minX(), _placement.titleOf(machine).minX());
}

double RoomSchematic::endOf(int machine) const {
  return std::max(_placement.framesOf(machine).monitor().maxX(), _placement.titleOf(machine).maxX());
}

double RoomSchematic::startForItsName() const {
  return transceivers().front().minX() - NAME_GAP - NAME_WIDTH - NAME_GAP - TERMINATOR;
}

double RoomSchematic::insideThePage(double x) const {
  return std::max(_page.minX() + MARGIN, std::min(x, _page.maxX() - MARGIN));
}

std::vector<PageRect> RoomSchematic::cableRows() const {
  std::vector<PageRect> rows;
  double                start = 0;
  for (int machine : machinesOnTheCable()) {
    const double height = cableOver(machine);
    if (rows.empty()) {
      start = insideThePage(std::min(startOf(machine), startForItsName()));
    }
    else if (rows.back().minY() == height) {
      rows.pop_back();
    }
    else {
      start = insideThePage(startOf(machine));
    }
    rows.push_back(PageRect(start, height, insideThePage(endOf(machine)) - start, CABLE));
  }
  return rows;
}

PageRect RoomSchematic::aroundTheAltos() const {
  double left  = startForItsName();
  double right = _page.minX();
  for (int machine = 0; machine < _wiring.machines(); machine++) {
    const PageRect& group = _placement.framesOf(machine).group();
    left  = std::min(left, std::min(startOf(machine), group.minX()) - PAST_THE_ALTO - CABLE);
    right = std::max(right, std::max(endOf(machine), group.maxX()) + PAST_THE_ALTO + CABLE);
  }
  for (const PlacedDevice& device : devices()) {
    right = std::max(right, device.frame().maxX() + PAST_THE_ALTO + CABLE);
  }
  return PageRect(insideThePage(left), _page.minY(), insideThePage(right) - insideThePage(left), _page.height());
}

CableRoute RoomSchematic::route() const {
  return _wiring.hasCable() ? CableRoute(cableRows(), aroundTheAltos()) : CableRoute({}, _page);
}

std::vector<PageRect> RoomSchematic::cable() const {
  return route().pieces();
}

std::vector<PageRect> RoomSchematic::cableName() const {
  if (!_wiring.hasCable()) {
    return {};
  }
  return { PageRect(cable().front().minX() + TERMINATOR + NAME_GAP, transceivers().front().minY() - NAME_HEIGHT, NAME_WIDTH, NAME_HEIGHT) };
}

std::vector<PageRect> RoomSchematic::drops() const {
  std::vector<PageRect> drops;
  for (int machine : machinesOnTheCable()) {
    drops.push_back(PageRect(_placement.framesOf(machine).monitor().midX() - DROP / 2, cableOver(machine), DROP, _placement.topOf(machine) - cableOver(machine)));
  }
  return drops;
}

std::vector<PageRect> RoomSchematic::transceivers() const {
  std::vector<PageRect> transceivers;
  for (int machine : machinesOnTheCable()) {
    transceivers.push_back(transceiverOf(machine));
  }
  return transceivers;
}

PageRect RoomSchematic::transceiverOf(int machine) const {
  return PageRect(_placement.framesOf(machine).monitor().midX() - TRANSCEIVER / 2, cableOver(machine) + (CABLE - TRANSCEIVER) / 2, TRANSCEIVER, TRANSCEIVER);
}

std::vector<DeviceLight> RoomSchematic::transceiverLights() const {
  std::vector<DeviceLight> lights;
  for (int machine : machinesOnTheCable()) {
    const PageRect transceiver = transceiverOf(machine);
    lights.push_back(DeviceLight(machine, AltoLights::TRANSCEIVER, PageRect(transceiver.midX() - TRANSCEIVER_LAMP / 2, transceiver.midY() - TRANSCEIVER_LAMP / 2, TRANSCEIVER_LAMP, TRANSCEIVER_LAMP)));
  }
  return lights;
}

std::vector<PageRect> RoomSchematic::terminators() const {
  return route().terminators(TERMINATOR);
}

std::vector<PlacedDevice> RoomSchematic::devicesOf(int machine) const {
  std::vector<PlacedDevice> placed;
  if (_wiring.hasDrawnDevices()) {
    return placed;
  }
  const std::vector<AltoDevice>& devices = _wiring.devicesOf(machine);
  for (size_t place = 0; place < devices.size(); place++) {
    placed.push_back(PlacedDevice(devices[place], _placement.framesOf(machine), SharedConversions::toInt(place), SharedConversions::toInt(devices.size()), _wiring.hasDevicesBeside()));
  }
  return placed;
}

std::vector<PlacedDevice> RoomSchematic::devices() const {
  std::vector<PlacedDevice> placed;
  for (int machine = 0; machine < _wiring.machines(); machine++) {
    const std::vector<PlacedDevice> devices = devicesOf(machine);
    placed.insert(placed.end(), devices.begin(), devices.end());
  }
  return placed;
}

std::vector<PageRect> RoomSchematic::coversOfTheWaves() const {
  std::vector<PageRect> covers;
  for (const PlacedDevice& device : devices()) {
    covers.push_back(device.icon());
    if (device.hasName()) {
      covers.push_back(device.plate());
    }
  }
  for (int machine = 0; machine < _wiring.machines(); machine++) {
    covers.push_back(_placement.framesOf(machine).screen());
  }
  return covers;
}

std::vector<DeviceLight> RoomSchematic::lights() const {
  std::vector<DeviceLight>    lights;
  const std::vector<PageRect> covers = coversOfTheWaves();
  for (int machine = 0; machine < _wiring.machines(); machine++) {
    for (const PlacedDevice& device : devicesOf(machine)) {
      const int      light = AltoLights::indexOf(device.device());
      const PageRect icon  = device.icon();
      if (AltoLights::isSound(light)) {
        lights.push_back(DeviceLight(machine, light, device.lamp(), SoundWaves(icon, PagePoint(icon.midX(), icon.midY()), covers)));
      }
      else if (light != AltoLights::NONE) {
        lights.push_back(DeviceLight(machine, light, device.lamp()));
      }
    }
  }
  return lights;
}

std::vector<PrintedSheets> RoomSchematic::printedSheets() const {
  std::vector<PrintedSheets> sheets;
  for (int machine = 0; machine < _wiring.machines(); machine++) {
    for (const PlacedDevice& device : devicesOf(machine)) {
      if (device.device().kind() == DeviceKind::DOVER) {
        sheets.push_back(PrintedSheets::ofAnIcon(machine, device.icon()));
      }
    }
  }
  return sheets;
}

std::vector<PageRect> RoomSchematic::cableWithItsTerminators() const {
  std::vector<PageRect> pieces = cable();
  for (const PageRect& terminator : terminators()) {
    pieces.push_back(terminator);
  }
  return pieces;
}

DrawnBox RoomSchematic::haloOf(const PageRect& rect, double corner) {
  return DrawnBox(PageRect(rect.minX() - HALO, rect.minY() - HALO, rect.width() + 2 * HALO, rect.height() + 2 * HALO), corner, WHITE, 0);
}

void RoomSchematic::addLines(const std::vector<PageRect>& lines, std::vector<DrawnBox>* boxes) {
  for (const PageRect& line : lines) {
    boxes->push_back(haloOf(line, 0));
  }
  for (const PageRect& line : lines) {
    boxes->push_back(DrawnBox(line, 0, INK, 0));
  }
}

void RoomSchematic::addEdged(const PageRect& rect, double corner, std::vector<DrawnBox>* boxes) {
  boxes->push_back(haloOf(rect, corner + HALO));
  boxes->push_back(DrawnBox(rect, corner, WHITE, EDGE));
}

std::vector<DrawnBox> RoomSchematic::boxes() const {
  std::vector<DrawnBox> boxes;
  addLines(drops(), &boxes);
  addLines(cableWithItsTerminators(), &boxes);
  for (const PageRect& transceiver : transceivers()) {
    addEdged(transceiver, TRANSCEIVER_CORNER, &boxes);
  }
  for (const PlacedDevice& device : devices()) {
    addLines({ device.wire() }, &boxes);
    addEdged(device.icon(), DEVICE_CORNER, &boxes);
  }
  return boxes;
}

bool RoomSchematic::reaches(const PageRect& place) const {
  for (const PlacedDevice& device : devices()) {
    if (device.frame().meets(place)) {
      return true;
    }
  }
  return false;
}
