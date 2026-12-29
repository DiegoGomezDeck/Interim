#include "SpeedBarsLayout.hpp"

#include "SharedConversions.hpp"

#include <algorithm>


SpeedBarsLayout::SpeedBarsLayout(const PageSize& chart, const SpeedBars& bars) :
  _chart(chart),
  _bars(bars)
{
}

double SpeedBarsLayout::topOf(double height) const {
  return _chart.height() * (1 - height);
}

int SpeedBarsLayout::firstBar() const {
  const int fitting = SharedConversions::truncated((_chart.width() + BAR_GAP) / (BAR_WIDTH + BAR_GAP));
  return std::max(0, _bars.size() - fitting);
}

PageRect SpeedBarsLayout::barFrame(int bar) const {
  const double fromTheEnd = (_bars.size() - bar) * (BAR_WIDTH + BAR_GAP) - BAR_GAP;
  const double top        = topOf(_bars.heightOf(bar));
  return PageRect(_chart.width() - fromTheEnd, top, BAR_WIDTH, _chart.height() - top);
}

double SpeedBarsLayout::averageY() const {
  return topOf(_bars.averageHeightFrom(firstBar()));
}
