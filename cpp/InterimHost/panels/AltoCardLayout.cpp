#include "AltoCardLayout.hpp"

#include <algorithm>


AltoCardLayout::AltoCardLayout(const PageSize& card, bool hasCommands, bool hasPowerButton, bool hasPrinter) :
  _card(card),
  _hasCommands(hasCommands),
  _hasPowerButton(hasPowerButton),
  _hasPrinter(hasPrinter)
{
}

double AltoCardLayout::commandsHeight(bool hasCommands) {
  return hasCommands ? COMMAND_HEIGHT + PADDING : 0;
}

double AltoCardLayout::printerHeight(bool hasPrinter) {
  return hasPrinter ? PRINTER_HEIGHT + PADDING : 0;
}

PageSize AltoCardLayout::sizeFor(const PageSize& available, double infoHeight, bool hasCommands, bool hasPrinter) {
  return PageSize(available.width(), std::min(available.height(), HEADER_HEIGHT + infoHeight + printerHeight(hasPrinter) + SHOT_HEIGHT + PADDING + commandsHeight(hasCommands)));
}

double AltoCardLayout::commandsTop() const {
  return _card.height() - commandsHeight(_hasCommands);
}

double AltoCardLayout::screenshotTop() const {
  return commandsTop() - PADDING - SHOT_HEIGHT;
}

double AltoCardLayout::printerTop() const {
  return screenshotTop() - printerHeight(_hasPrinter);
}

double AltoCardLayout::nameRight() const {
  return _hasPowerButton ? powerFrame().minX() - POWER_GAP : _card.width() - PADDING;
}

PageRect AltoCardLayout::nameFrame() const {
  return PageRect(closeFrame().width(), 0, nameRight() - closeFrame().width(), HEADER_HEIGHT);
}

PageRect AltoCardLayout::powerFrame() const {
  return PageRect(_card.width() - PADDING - POWER_WIDTH, (HEADER_HEIGHT - POWER_HEIGHT) / 2, POWER_WIDTH, POWER_HEIGHT);
}

PageRect AltoCardLayout::closeFrame() const {
  return PageRect(0, 0, HEADER_HEIGHT, HEADER_HEIGHT);
}

PageRect AltoCardLayout::infoFrame() const {
  return PageRect(0, HEADER_HEIGHT, _card.width(), std::max(0.0, printerTop() - HEADER_HEIGHT));
}

PageRect AltoCardLayout::printerFrame() const {
  return PageRect(PADDING, printerTop(), _card.width() - 2 * PADDING, PRINTER_HEIGHT);
}

PageRect AltoCardLayout::screenshotFrame() const {
  return PageRect(PADDING, screenshotTop(), _card.width() - 2 * PADDING, SHOT_HEIGHT);
}

PageRect AltoCardLayout::commandListFrame() const {
  return PageRect(PADDING, commandsTop(), typeFrame().minX() - COMMAND_GAP - PADDING, COMMAND_HEIGHT);
}

PageRect AltoCardLayout::typeFrame() const {
  return PageRect(_card.width() - PADDING - TYPE_WIDTH, commandsTop(), TYPE_WIDTH, COMMAND_HEIGHT);
}
