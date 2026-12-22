#include "AltoCardLayout.hpp"

#include <algorithm>


AltoCardLayout::AltoCardLayout(const PageSize& card, int commands) :
  _card(card),
  _commands(commands)
{
}

double AltoCardLayout::heightOf(int commands) {
  return commands == 0 ? 0 : commands * (COMMAND_HEIGHT + COMMAND_GAP) + PADDING - COMMAND_GAP;
}

PageSize AltoCardLayout::sizeFor(const PageSize& available, double infoHeight, int commands) {
  return PageSize(available.width(), std::min(available.height(), HEADER_HEIGHT + infoHeight + heightOf(commands)));
}

double AltoCardLayout::commandsHeight() const {
  return std::min(heightOf(_commands), _card.height() * COMMANDS_SHARE_OF_CARD);
}

PageRect AltoCardLayout::nameFrame() const {
  return PageRect(PADDING, 0, _card.width() - PADDING - HEADER_HEIGHT, HEADER_HEIGHT);
}

PageRect AltoCardLayout::closeFrame() const {
  return PageRect(_card.width() - HEADER_HEIGHT, 0, HEADER_HEIGHT, HEADER_HEIGHT);
}

PageRect AltoCardLayout::infoFrame() const {
  return PageRect(0, HEADER_HEIGHT, _card.width(), std::max(0.0, _card.height() - HEADER_HEIGHT - commandsHeight()));
}

PageRect AltoCardLayout::commandsFrame() const {
  return PageRect(0, _card.height() - commandsHeight(), _card.width(), commandsHeight());
}

PageSize AltoCardLayout::commandsSize() const {
  return PageSize(_card.width(), heightOf(_commands));
}

PageRect AltoCardLayout::commandFrame(int command) const {
  return PageRect(PADDING, command * (COMMAND_HEIGHT + COMMAND_GAP), _card.width() - 2 * PADDING, COMMAND_HEIGHT);
}
