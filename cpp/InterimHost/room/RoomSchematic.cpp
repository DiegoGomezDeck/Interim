#include "RoomSchematic.hpp"

#include "SharedConversions.hpp"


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

std::vector<double> RoomSchematic::cableHeights() const {
  std::vector<double> heights;
  for (int machine : machinesOnTheCable()) {
    if (heights.empty() || heights.back() != cableOver(machine)) {
      heights.push_back(cableOver(machine));
    }
  }
  return heights;
}

PageRect RoomSchematic::terminatorAt(double left, double cableHeight) const {
  return PageRect(left, cableHeight + (CABLE - TERMINATOR) / 2, TERMINATOR, TERMINATOR);
}

std::vector<PageRect> RoomSchematic::cable() const {
  const std::vector<double> heights = cableHeights();
  std::vector<PageRect>     pieces;
  for (double height : heights) {
    pieces.push_back(PageRect(_page.minX() + MARGIN, height, _page.width() - 2 * MARGIN, CABLE));
  }
  if (heights.size() > 1) {
    pieces.push_back(PageRect(_page.minX() + MARGIN, heights.front(), CABLE, heights.back() + CABLE - heights.front()));
  }
  return pieces;
}

std::vector<PageRect> RoomSchematic::cableName() const {
  if (!_wiring.hasCable()) {
    return {};
  }
  return { PageRect(_page.minX() + MARGIN + TERMINATOR + NAME_GAP, cableHeights().front() - NAME_GAP - NAME_HEIGHT, NAME_WIDTH, NAME_HEIGHT) };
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
    transceivers.push_back(PageRect(_placement.framesOf(machine).monitor().midX() - TRANSCEIVER / 2, cableOver(machine) + (CABLE - TRANSCEIVER) / 2, TRANSCEIVER, TRANSCEIVER));
  }
  return transceivers;
}

std::vector<PageRect> RoomSchematic::terminators() const {
  const std::vector<double> heights = cableHeights();
  std::vector<PageRect>     terminators;
  if (heights.size() == 1) {
    terminators.push_back(terminatorAt(_page.minX() + MARGIN, heights.front()));
  }
  for (double height : heights) {
    terminators.push_back(terminatorAt(_page.maxX() - MARGIN - TERMINATOR, height));
  }
  return terminators;
}

std::vector<PlacedDevice> RoomSchematic::devices() const {
  std::vector<PlacedDevice> placed;
  for (int machine = 0; machine < _wiring.machines(); machine++) {
    const std::vector<AltoDevice>& devices = _wiring.devicesOf(machine);
    for (size_t place = 0; place < devices.size(); place++) {
      placed.push_back(PlacedDevice(devices[place], _placement.framesOf(machine), SharedConversions::toInt(place), SharedConversions::toInt(devices.size()), _wiring.hasDevicesBeside()));
    }
  }
  return placed;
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
