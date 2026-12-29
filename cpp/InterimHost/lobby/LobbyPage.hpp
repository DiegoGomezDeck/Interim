#ifndef LobbyPage_hpp
#define LobbyPage_hpp

#include "lobby/LobbyCardShape.hpp"
#include "panels/PageSize.hpp"


class LobbyPage {
private:
  static constexpr double WIDEST           = 1240;
  static constexpr double COMPACT_WIDTH    = 700;
  static constexpr double COMPACT_HEIGHT   = 500;
  static constexpr double CARD_WIDTH       = 240;
  static constexpr double SMALL_CARD_WIDTH = 160;
  static constexpr double GAP              = 20;
  static constexpr double COMPACT_GAP      = 10;
  static constexpr double MARGIN           = 24;
  static constexpr double COMPACT_MARGIN   = 12;

  const PageSize _page;

  double margin() const;

  double contentWidth() const;

  double narrowestCard() const;

public:
  explicit LobbyPage(const PageSize& page);

  bool isCompact() const;

  bool hasItsToolsInARow() const;

  double gap() const;

  double sideMargin() const;

  int columns() const;

  double cardWidth() const;

  LobbyCardShape cardShape(double bodyHeight) const;

};


#endif
