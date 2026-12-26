#ifndef RightPanelLayout_hpp
#define RightPanelLayout_hpp

#include "panels/PageRect.hpp"


class RightPanelLayout {
private:
  static constexpr double SPACING       = 8;
  static constexpr double BUTTON_HEIGHT = 44;
  static constexpr double CLOSE_WIDTH   = 44;

  const PageRect _area;
  const int      _buttons;

  RightPanelLayout(const PageRect& area, int buttons);

  PageRect buttonFrame(int button) const;

  PageRect besideTheCloseButton() const;

  PageRect leftHalfOf(const PageRect& strip) const;

  PageRect rightHalfOf(const PageRect& strip) const;

public:
  explicit RightPanelLayout(const PageRect& area);

  static RightPanelLayout withOverviewButton(const PageRect& area);

  RightPanelLayout withStoryButton() const;

  PageRect closeButtonFrame() const;

  PageRect lobbyButtonFrame() const;

  PageRect saveButtonFrame() const;

  PageRect overviewButtonFrame() const;

  PageRect storyButtonFrame() const;

  PageRect titleBarsFrame() const;

  PageRect backgroundFrame() const;

  PageRect borderFrame() const;

  PageRect infoFrame() const;

};


#endif
