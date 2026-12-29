#ifndef SpeedBars_hpp
#define SpeedBars_hpp

#include "session/Speed.hpp"

#include <vector>


class SpeedBars {
private:
  static constexpr int    BARS      = 40;
  static constexpr int    OLDEST    = 0;
  static constexpr double REAL_TIME = 1;

  std::vector<Speed> _speeds;

  const Speed& speedOf(int bar) const;

public:
  SpeedBars();

  void add(const Speed& speed);

  void clear();

  int size() const;

  double heightOf(int bar) const;

  bool isBelowRealTime(int bar) const;

  double averageHeightFrom(int first) const;

};


#endif
