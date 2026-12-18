#ifndef RightPanelLayout_hpp
#define RightPanelLayout_hpp

#include "PageRect.hpp"


class RightPanelLayout {
private:
  static constexpr double SPACING     = 8;
  static constexpr double RUNS_HEIGHT = 44;

  const PageRect _area;

public:
  explicit RightPanelLayout(const PageRect& area);

  PageRect runsButtonFrame() const;

  PageRect mouseButtonsArea() const;

};


#endif
