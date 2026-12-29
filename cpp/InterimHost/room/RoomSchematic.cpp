#include "RoomSchematic.hpp"

#include <algorithm>


RoomSchematic::RoomSchematic(const PageRect& page, const ScreenPlacement& placement, const RoomWiring& wiring) :
  _page(page),
  _placement(placement),
  _wiring(wiring)
{
}

double RoomSchematic::topOf(int machine) const {
  return std::min(_placement.framesOf(machine).monitor().minY(), _placement.titleOf(machine).minY());
}

double RoomSchematic::cableOver(int machine) const {
  return topOf(machine) - CABLE_ABOVE - CABLE;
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
    pieces.emplace_back(_page.minX() + MARGIN, height, _page.width() - 2 * MARGIN, CABLE);
  }
  if (heights.size() > 1) {
    pieces.emplace_back(_page.minX() + MARGIN, heights.front(), CABLE, heights.back() + CABLE - heights.front());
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
    drops.emplace_back(_placement.framesOf(machine).monitor().midX() - DROP / 2, cableOver(machine), DROP, topOf(machine) - cableOver(machine));
  }
  return drops;
}

std::vector<PageRect> RoomSchematic::transceivers() const {
  std::vector<PageRect> transceivers;
  for (int machine : machinesOnTheCable()) {
    transceivers.emplace_back(_placement.framesOf(machine).monitor().midX() - TRANSCEIVER / 2, cableOver(machine) + (CABLE - TRANSCEIVER) / 2, TRANSCEIVER, TRANSCEIVER);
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
      placed.emplace_back(devices[place], _placement.framesOf(machine), (int) place, (int) devices.size(), _wiring.hasDevicesBeside());
    }
  }
  return placed;
}

bool RoomSchematic::reaches(const PageRect& place) const {
  const std::vector<PlacedDevice> placed = devices();
  return std::any_of(placed.begin(), placed.end(), [&place](const PlacedDevice& device) { return device.frame().meets(place); });
}
