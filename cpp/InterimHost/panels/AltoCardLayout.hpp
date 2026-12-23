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

  const PageSize _card;
  const bool     _hasCommands;

  static double commandsHeight(bool hasCommands);

  double commandsTop() const;

public:
  AltoCardLayout(const PageSize& card, bool hasCommands);

  static PageSize sizeFor(const PageSize& available, double infoHeight, bool hasCommands);

  PageRect nameFrame() const;

  PageRect closeFrame() const;

  PageRect infoFrame() const;

  PageRect commandListFrame() const;

  PageRect typeFrame() const;

};


#endif
