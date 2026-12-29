#ifndef KeyboardPanelLayout_hpp
#define KeyboardPanelLayout_hpp

#include "panels/PageRect.hpp"


class KeyboardPanelLayout {
private:
  static constexpr double SPACING        = 4;
  static constexpr double ROW_SHARE      = 52.0 / 256;
  static constexpr double CLOSE_COLUMNS  = 2;
  static constexpr double BUTTON_COLUMNS = 2.5;
  static constexpr double PASTE_COLUMN   = 2;
  static constexpr double COMMAND_COLUMN = 5;
  static constexpr double MOUSE_COLUMN   = 8;
  static constexpr double NARROW         = 700;

  const PageRect _area;

  double rowHeight() const;

  double keyWidth() const;

  PageRect buttonFrame(double column, double columns) const;

public:
  explicit KeyboardPanelLayout(const PageRect& area);

  bool hasRoomForDetails() const;

  PageRect keysArea() const;

  PageRect closeFrame() const;

  PageRect pasteFrame() const;

  PageRect commandFrame() const;

  PageRect mouseButtonsArea() const;

};


#endif
