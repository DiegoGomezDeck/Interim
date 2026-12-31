#include "CableLevels.hpp"


CableLevels::CableLevels(const ScreenPlacement& placement, double above) :
  _placement(placement),
  _above(above),
  _rows()
{
  for (int machine : fromTheHighest()) {
    if (_rows.empty() || !(over(machine) == over(_rows.back().front()) || standsBeside(machine, _rows.back()))) {
      _rows.push_back({});
    }
    _rows.back().push_back(machine);
  }
}

double CableLevels::over(int machine) const {
  return _placement.topOf(machine) - _above;
}

std::vector<int> CableLevels::fromTheHighest() const {
  std::vector<int> machines;
  for (int machine : _placement.machines()) {
    machines.push_back(machine);
    for (size_t place = machines.size() - 1; place > 0 && over(machine) < over(machines[place - 1]); place--) {
      machines[place]     = machines[place - 1];
      machines[place - 1] = machine;
    }
  }
  return machines;
}

bool CableLevels::isUnderAnother(int machine) const {
  const PageRect& body = _placement.framesOf(machine).body();
  for (int other : _placement.machines()) {
    const PageRect& above = _placement.framesOf(other).body();
    if (above.maxY() <= body.minY() && above.minX() < body.maxX() && body.minX() < above.maxX()) {
      return true;
    }
  }
  return false;
}

bool CableLevels::standsBeside(int machine, const std::vector<int>& row) const {
  for (int other : row) {
    if (over(machine) < _placement.framesOf(other).body().maxY()) {
      return !isUnderAnother(machine);
    }
  }
  return false;
}

const std::vector<std::vector<int>>& CableLevels::rows() const {
  return _rows;
}

double CableLevels::levelOf(int machine) const {
  for (const std::vector<int>& row : _rows) {
    for (int other : row) {
      if (other == machine) {
        return over(row.front());
      }
    }
  }
  return over(machine);
}

bool CableLevels::runsBelow(int machine) const {
  const PageRect& body = _placement.framesOf(machine).body();
  for (const std::vector<int>& row : _rows) {
    if (over(row.front()) > body.minY() && over(row.front()) < body.maxY()) {
      return true;
    }
  }
  return false;
}
