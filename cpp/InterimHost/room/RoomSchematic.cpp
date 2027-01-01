#include "RoomSchematic.hpp"

#include "SharedConversions.hpp"
#include "room/AltoLights.hpp"

#include <algorithm>


RoomSchematic::RoomSchematic(const PageRect& page, const ScreenPlacement& placement, const RoomWiring& wiring) :
  _page(page),
  _placement(placement),
  _wiring(wiring),
  _levels(placement, CABLE_ABOVE + CABLE)
{
}

double RoomSchematic::cableOver(int machine) const {
  return _levels.levelOf(machine);
}

std::vector<int> RoomSchematic::machinesShown() const {
  std::vector<int> machines;
  for (int machine : _placement.machines()) {
    if (machine < _wiring.machines()) {
      machines.push_back(machine);
    }
  }
  return machines;
}

std::vector<int> RoomSchematic::machinesOnTheCable() const {
  std::vector<int> machines;
  for (int machine : machinesShown()) {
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

PageRect RoomSchematic::firstTransceiver() const {
  const std::vector<int> row   = machinesByRow().front();
  int                    first = row.front();
  for (int machine : row) {
    first = startOf(machine) < startOf(first) ? machine : first;
  }
  return transceiverOf(first);
}

double RoomSchematic::startForItsName() const {
  return firstTransceiver().minX() - NAME_GAP - NAME_WIDTH - NAME_GAP - TERMINATOR;
}

double RoomSchematic::insideThePage(double x) const {
  return std::max(_page.minX() + MARGIN, std::min(x, _page.maxX() - MARGIN));
}

std::vector<std::vector<int>> RoomSchematic::machinesByRow() const {
  std::vector<std::vector<int>> rows;
  for (const std::vector<int>& row : _levels.rows()) {
    std::vector<int> onTheCable;
    for (int machine : row) {
      if (_wiring.isOnTheCable(machine)) {
        onTheCable.push_back(machine);
      }
    }
    if (!onTheCable.empty()) {
      rows.push_back(onTheCable);
    }
  }
  return rows;
}

std::vector<PageRect> RoomSchematic::cableRows() const {
  std::vector<PageRect> rows;
  for (const std::vector<int>& row : machinesByRow()) {
    double start = rows.empty() ? startForItsName() : _page.maxX();
    double end   = _page.minX();
    for (int machine : row) {
      start = std::min(start, startOf(machine));
      end   = std::max(end, endOf(machine));
    }
    rows.push_back(PageRect(insideThePage(start), cableOver(row.front()), insideThePage(end) - insideThePage(start), CABLE));
  }
  return rows;
}

bool RoomSchematic::hasTheCableBelow() const {
  for (int machine : machinesShown()) {
    if (_levels.runsBelow(machine)) {
      return true;
    }
  }
  return false;
}

PageRect RoomSchematic::aroundTheAltos() const {
  const bool hasOneBeside = hasTheCableBelow();
  double     left         = hasOneBeside ? _page.maxX() : startForItsName();
  double     right        = _page.minX();
  double     beside       = _page.minX();
  for (int machine : machinesShown()) {
    const PageRect& group = _placement.framesOf(machine).group();
    if (_levels.runsBelow(machine)) {
      beside = std::max(beside, std::max(endOf(machine), group.maxX()) + OFF_THE_ONE_BESIDE);
    }
    else {
      left = std::min(left, std::min(startOf(machine), group.minX()) - PAST_THE_ALTO - CABLE);
    }
    right = std::max(right, std::max(endOf(machine), group.maxX()) + PAST_THE_ALTO + CABLE);
  }
  for (const PlacedDevice& device : devices()) {
    right = std::max(right, device.frame().maxX() + PAST_THE_ALTO + CABLE);
  }
  left = std::max(left, beside);
  return PageRect(insideThePage(left), _page.minY(), insideThePage(right) - insideThePage(left), _page.height());
}

CableRoute RoomSchematic::route() const {
  return _wiring.hasCable() ? CableRoute(cableRows(), aroundTheAltos(), !hasTheCableBelow()) : CableRoute({}, _page, true);
}

std::vector<PageRect> RoomSchematic::cable() const {
  return route().pieces();
}

std::vector<PageRect> RoomSchematic::signalLine() const {
  std::vector<PageRect> lines;
  for (const PageRect& piece : cable()) {
    lines.push_back(grown(piece, -INSULATION));
  }
  for (const PageRect& terminator : terminators()) {
    lines = uncovered(lines, terminator);
  }
  for (const PageRect& transceiver : transceivers()) {
    lines = uncovered(lines, grown(transceiver, HALO));
  }
  return lines;
}

std::vector<PageRect> RoomSchematic::uncovered(const std::vector<PageRect>& lines, const PageRect& cover) {
  std::vector<PageRect> parts;
  for (const PageRect& line : lines) {
    if (!line.meets(cover)) {
      parts.push_back(line);
      continue;
    }
    if (line.minX() < cover.minX()) {
      parts.push_back(PageRect(line.minX(), line.minY(), cover.minX() - line.minX(), line.height()));
    }
    if (line.maxX() > cover.maxX()) {
      parts.push_back(PageRect(cover.maxX(), line.minY(), line.maxX() - cover.maxX(), line.height()));
    }
  }
  return parts;
}

PageRect RoomSchematic::grown(const PageRect& rect, double by) {
  return PageRect(rect.minX() - by, rect.minY() - by, rect.width() + 2 * by, rect.height() + 2 * by);
}

std::vector<PageRect> RoomSchematic::cableName() const {
  if (!_wiring.hasCable()) {
    return {};
  }
  return { PageRect(cable().front().minX() + TERMINATOR + NAME_GAP, firstTransceiver().minY() - NAME_HEIGHT, NAME_WIDTH, NAME_HEIGHT) };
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
  for (int machine : machinesShown()) {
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
  for (int machine : machinesShown()) {
    covers.push_back(_placement.framesOf(machine).screen());
  }
  return covers;
}

std::vector<DeviceLight> RoomSchematic::lights() const {
  std::vector<DeviceLight>    lights;
  const std::vector<PageRect> covers = coversOfTheWaves();
  for (int machine : machinesShown()) {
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
  for (int machine : machinesShown()) {
    for (const PlacedDevice& device : devicesOf(machine)) {
      if (_wiring.countsSheetsOn(device.device(), machine)) {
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
  return DrawnBox(grown(rect, HALO), corner, WHITE, 0);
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

std::vector<HelpPlace> RoomSchematic::helpPlaces() const {
  std::vector<HelpPlace> places;
  for (const PageRect& name : cableName()) {
    places.push_back(HelpPlace::ethernetAt(name));
  }
  for (int machine : machinesShown()) {
    for (const PlacedDevice& device : devicesOf(machine)) {
      places.push_back(HelpPlace::deviceAt(device.device(), machine, device.frame()));
    }
  }
  return places;
}
