#ifndef KeyboardPanelLayout_hpp
#define KeyboardPanelLayout_hpp

#include "PageRect.hpp"


class KeyboardPanelLayout {
private:
  static constexpr double SPACING       = 4;
  static constexpr double ROW_HEIGHT    = 52;
  static constexpr double PASTE_COLUMNS = 2.5;
  static constexpr double MOUSE_COLUMN  = 3;

  const PageRect _area;

  double keyWidth() const;

public:
  explicit KeyboardPanelLayout(const PageRect& area);

  PageRect keysArea() const;

  PageRect pasteFrame() const;

  PageRect mouseButtonsArea() const;

};


#endif
