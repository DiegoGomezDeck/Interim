#ifndef SetupLayout_hpp
#define SetupLayout_hpp

#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"


class SetupLayout {
private:
  static constexpr double MARGIN           = 8;
  static constexpr double PADDING          = 14;
  static constexpr double HEADER_PADDING   = 8;
  static constexpr double LOWEST_HEADER    = 60;
  static constexpr double TITLE_HEIGHT     = 22;
  static constexpr double LINE_HEIGHT      = 16;
  static constexpr double BACK_WIDTH       = 92;
  static constexpr double BACK_HEIGHT      = 44;
  static constexpr double BACK_GAP         = 10;
  static constexpr double FOOT_TOP         = 2;
  static constexpr double SKIP_HEIGHT      = 52;
  static constexpr double GO_GAP           = 2;
  static constexpr double GO_HEIGHT        = 52;
  static constexpr double LOW_GO_HEIGHT    = 44;
  static constexpr double LOW_PANEL        = 500;
  static constexpr double BOTTOM           = 10;
  static constexpr double BOX_TITLE_HEIGHT = 33;
  static constexpr double BANNER_PADDING   = 10;
  static constexpr double OVER_THE_BUTTON  = 8;
  static constexpr double TAKE_HEIGHT      = 44;

  const PageSize _panel;
  const bool     _hasBack;
  const bool     _hasStart;
  const double   _bannerText;
  const double   _settings;

  double innerWidth() const;

  double textsHeight() const;

  double headerHeight() const;

  double goHeight() const;

  double footHeight() const;

  PageRect textAt(double top, double height) const;

  PageRect asWideAsThePanel(double top, double height) const;

public:
  SetupLayout(const PageSize& panel, bool hasBack, bool hasStart, double bannerText, double settings);

  PageRect headerFrame() const;

  PageRect backFrame() const;

  PageRect titleFrame() const;

  PageRect roomFrame() const;

  PageRect startFrame() const;

  PageRect scrollFrame() const;

  PageRect bannerFrame() const;

  PageRect bannerTextFrame() const;

  PageRect takeFrame() const;

  PageRect boxFrame() const;

  PageRect boxTitleFrame() const;

  PageRect settingsFrame() const;

  double contentHeight() const;

  PageRect footFrame() const;

  PageRect skipFrame() const;

  PageRect goFrame() const;

};


#endif
