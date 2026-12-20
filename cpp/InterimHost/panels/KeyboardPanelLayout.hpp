#ifndef KeyboardPanelLayout_hpp
#define KeyboardPanelLayout_hpp

#include "panels/PageRect.hpp"


class KeyboardPanelLayout {
private:
  static constexpr double SPACING        = 4;
  static constexpr double ROW_SHARE      = 52.0 / 256;
  static constexpr double BUTTON_COLUMNS = 2.5;
  static constexpr double COMMAND_COLUMN = 3;
  static constexpr double MOUSE_COLUMN   = 6;

  const PageRect _area;

  double rowHeight() const;

  double keyWidth() const;

  PageRect buttonFrame(double column) const;

public:
  explicit KeyboardPanelLayout(const PageRect& area);

  PageRect keysArea() const;

  PageRect pasteFrame() const;

  PageRect commandFrame() const;

  PageRect mouseButtonsArea() const;

};


#endif
