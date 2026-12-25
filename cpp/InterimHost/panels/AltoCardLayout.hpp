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
  static constexpr double PRINTER_HEIGHT = 200;
  static constexpr double SHOT_HEIGHT    = 32;

  const PageSize _card;
  const bool     _hasCommands;
  const bool     _hasPowerButton;
  const bool     _hasPrinter;

  static double commandsHeight(bool hasCommands);

  static double printerHeight(bool hasPrinter);

  double commandsTop() const;

  double screenshotTop() const;

  double printerTop() const;

  double nameRight() const;

public:
  AltoCardLayout(const PageSize& card, bool hasCommands, bool hasPowerButton, bool hasPrinter);

  static PageSize sizeFor(const PageSize& available, double infoHeight, bool hasCommands, bool hasPrinter);

  PageRect nameFrame() const;

  PageRect powerFrame() const;

  PageRect closeFrame() const;

  PageRect infoFrame() const;

  PageRect printerFrame() const;

  PageRect screenshotFrame() const;

  PageRect commandListFrame() const;

  PageRect typeFrame() const;

};


#endif
