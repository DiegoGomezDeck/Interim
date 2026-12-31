#ifndef AppearanceLayout_hpp
#define AppearanceLayout_hpp

#include "panels/PageRect.hpp"


class AppearanceLayout {
private:
  static constexpr double LEFT                         = 14;
  static constexpr double RIGHT                        = 8;
  static constexpr double TITLE_BARS_HEIGHT            = 48;
  static constexpr double WIRING_HEIGHT                = 52;
  static constexpr double HARDWARE_SOUND_HEIGHT        = 52;
  static constexpr double FANS_AND_MOTORS_HEIGHT       = 52;
  static constexpr double ROOM_BUTTON_HEIGHT           = 52;
  static constexpr double BACKGROUND_AND_BORDER_HEIGHT = 44;
  static constexpr double LINE                         = 1;
  static constexpr double PADDING                      = 4;
  static constexpr double NAME_WIDTH                   = 88;
  static constexpr double NAME_HEIGHT                  = 33;
  static constexpr double NAME_GAP                     = 8;
  static constexpr double SWATCHES_HEIGHT              = 44;
  static constexpr double LEAST_SWATCHES               = 270;

  const double _width;
  const bool   _offersWiring;
  const bool   _showsBackgroundAndBorder;

  PageRect rowUnder(const PageRect& row, double height) const;

  PageRect fullRowUnder(const PageRect& row, double height) const;

  double lookHeight() const;

  double besideTheName() const;

  bool fitsBesideTheName() const;

  PageRect swatchesFrame() const;

public:
  explicit AppearanceLayout(double width);

  AppearanceLayout(double width, bool offersWiring, bool showsBackgroundAndBorder);

  PageRect titleBarsFrame() const;

  PageRect wiringFrame() const;

  PageRect hardwareSoundFrame() const;

  PageRect fansAndMotorsFrame() const;

  PageRect roomButtonFrame() const;

  PageRect altosFrame() const;

  PageRect backgroundAndBorderFrame() const;

  PageRect backgroundFrame() const;

  PageRect borderFrame() const;

  PageRect lookNameFrame() const;

  PageRect swatchFrame(int swatch, int swatches) const;

  double height() const;

};


#endif
