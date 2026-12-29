#ifndef PanelButton_hpp
#define PanelButton_hpp

#include "panels/PageRect.hpp"


class PanelButton {
private:
  static constexpr double SIZE   = 44;
  static constexpr double MARGIN = 12;

  const PageRect _page;

public:
  explicit PanelButton(const PageRect& page);

  PageRect frame() const;

  PageRect pageAbove() const;

  PageRect pageBeside() const;

};


#endif
