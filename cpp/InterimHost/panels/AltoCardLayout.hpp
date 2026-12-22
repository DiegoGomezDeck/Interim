#ifndef AltoCardLayout_hpp
#define AltoCardLayout_hpp

#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"


class AltoCardLayout {
private:
  static constexpr double PADDING                = 14;
  static constexpr double HEADER_HEIGHT          = 44;
  static constexpr double COMMAND_HEIGHT         = 44;
  static constexpr double COMMAND_GAP            = 6;
  static constexpr double COMMANDS_SHARE_OF_CARD = 0.5;

  const PageSize _card;
  const int      _commands;

  static double heightOf(int commands);

  double commandsHeight() const;

public:
  AltoCardLayout(const PageSize& card, int commands);

  static PageSize sizeFor(const PageSize& available, double infoHeight, int commands);

  PageRect nameFrame() const;

  PageRect closeFrame() const;

  PageRect infoFrame() const;

  PageRect commandsFrame() const;

  PageSize commandsSize() const;

  PageRect commandFrame(int command) const;

};


#endif
