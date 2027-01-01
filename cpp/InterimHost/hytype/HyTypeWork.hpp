#ifndef HyTypeWork_hpp
#define HyTypeWork_hpp

#include "hytype/HyTypeStrike.hpp"

#include <vector>


class HyTypeWork {
private:
  double                    _across;
  double                    _down;
  bool                      _isAtWork;
  bool                      _hasNewSheet;
  std::vector<HyTypeStrike> _strikes;

public:
  HyTypeWork();

  void carriageAt(double across);

  void paperAt(double down);

  void takeNewSheet();

  void struck();

  void recover(const std::vector<HyTypeStrike>& strikes);

  void startFrame();

  bool isAtWork() const;

  bool hasNewSheet() const;

  bool isToShow() const;

  double across() const;

  double down() const;

  const std::vector<HyTypeStrike>& strikes() const;

};


#endif
