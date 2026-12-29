#include "LobbyPage.hpp"

#include "SharedConversions.hpp"

#include <algorithm>
#include <cmath>


LobbyPage::LobbyPage(const PageSize& page) :
  _page(page)
{
}

bool LobbyPage::isCompact() const {
  return _page.width() <= COMPACT_WIDTH || _page.height() <= COMPACT_HEIGHT;
}

bool LobbyPage::hasItsToolsInARow() const {
  return _page.height() <= COMPACT_HEIGHT && _page.width() > _page.height();
}

double LobbyPage::gap() const {
  return isCompact() ? COMPACT_GAP : GAP;
}

double LobbyPage::margin() const {
  return isCompact() ? COMPACT_MARGIN : MARGIN;
}

double LobbyPage::contentWidth() const {
  return std::max(0.0, std::min(_page.width(), WIDEST) - 2 * margin());
}

double LobbyPage::sideMargin() const {
  return (_page.width() - contentWidth()) / 2;
}

double LobbyPage::narrowestCard() const {
  return isCompact() ? SMALL_CARD_WIDTH : CARD_WIDTH;
}

int LobbyPage::columns() const {
  return std::max(1, SharedConversions::truncated((contentWidth() + gap()) / (narrowestCard() + gap())));
}

double LobbyPage::cardWidth() const {
  return std::floor((contentWidth() - (columns() - 1) * gap()) / columns());
}

LobbyCardShape LobbyPage::cardShape(double bodyHeight) const {
  return isCompact() ? LobbyCardShape::small(cardWidth(), bodyHeight) : LobbyCardShape::large(cardWidth(), bodyHeight);
}
