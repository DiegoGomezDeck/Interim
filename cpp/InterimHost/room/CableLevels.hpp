#ifndef CableLevels_hpp
#define CableLevels_hpp

#include "room/ScreenPlacement.hpp"

#include <vector>


class CableLevels {
private:
  const ScreenPlacement         _placement;
  const double                  _above;
  std::vector<std::vector<int>> _rows;

  double over(int machine) const;

  std::vector<int> fromTheHighest() const;

  bool isUnderAnother(int machine) const;

  bool standsBeside(int machine, const std::vector<int>& row) const;

public:
  CableLevels(const ScreenPlacement& placement, double above);

  const std::vector<std::vector<int>>& rows() const;

  double levelOf(int machine) const;

  bool runsBelow(int machine) const;

};


#endif
