#ifndef AltoCardLayout_hpp
#define AltoCardLayout_hpp

#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"


class AltoCardLayout {
private:
  static constexpr double PADDING        = 14;
  static constexpr double HEADER_HEIGHT  = 44;
  static constexpr double COMMAND_HEIGHT = 44;
  static constexpr double COMMAND_GAP    = 6;
  static constexpr double TYPE_WIDTH     = 44;
  static constexpr double POWER_WIDTH    = 84;
  static constexpr double POWER_HEIGHT   = 32;
  static constexpr double POWER_GAP      = 6;

  const PageSize _card;
  const bool     _hasCommands;
  const bool     _hasPowerButton;

  static double commandsHeight(bool hasCommands);

  double commandsTop() const;

  double nameRight() const;

public:
  AltoCardLayout(const PageSize& card, bool hasCommands, bool hasPowerButton);

  static PageSize sizeFor(const PageSize& available, double infoHeight, bool hasCommands);

  PageRect nameFrame() const;

  PageRect powerFrame() const;

  PageRect closeFrame() const;

  PageRect infoFrame() const;

  PageRect commandListFrame() const;

  PageRect typeFrame() const;

};


#endif
