#ifndef SpeedBarsLayout_hpp
#define SpeedBarsLayout_hpp

#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"
#include "panels/SpeedBars.hpp"


class SpeedBarsLayout {
private:
  static constexpr double BAR_WIDTH = 2;
  static constexpr double BAR_GAP   = 1;

  const PageSize   _chart;
  const SpeedBars& _bars;

  double topOf(double height) const;

public:
  SpeedBarsLayout(const PageSize& chart, const SpeedBars& bars);

  int firstBar() const;

  PageRect barFrame(int bar) const;

  double averageY() const;

};


#endif
