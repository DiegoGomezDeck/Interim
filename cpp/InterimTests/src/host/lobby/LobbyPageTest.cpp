#include "lobby/LobbyPage.hpp"

#include "doctest.h"


static const PageSize IPAD_PORTRAIT(834, 1210);
static const PageSize IPAD_LANDSCAPE(1210, 834);
static const PageSize IPHONE_PORTRAIT(402, 874);
static const PageSize IPHONE_LANDSCAPE(750, 402);

TEST_CASE("LobbyPage fits as many upright cards of at least 240 side by side as the page takes, 20 apart and 24 from its sides, as the web lobby does") {
  const LobbyPage portrait(IPAD_PORTRAIT);
  const LobbyPage landscape(IPAD_LANDSCAPE);
  CHECK(portrait.columns() == 3);
  CHECK(portrait.cardWidth() == 248);
  CHECK(landscape.columns() == 4);
  CHECK(landscape.cardWidth() == 275);
  CHECK(portrait.gap() == 20);
  CHECK(portrait.sideMargin() == 24);
  CHECK_FALSE(portrait.isCompact());
}

TEST_CASE("LobbyPage puts small cards of at least 160, 10 apart and 12 from its sides, on a page as narrow or as low as an iPhone's, two a row in portrait and four in landscape") {
  const LobbyPage portrait(IPHONE_PORTRAIT);
  const LobbyPage landscape(IPHONE_LANDSCAPE);
  CHECK(portrait.isCompact());
  CHECK(portrait.columns() == 2);
  CHECK(portrait.cardWidth() == 184);
  CHECK(portrait.gap() == 10);
  CHECK(portrait.sideMargin() == 12);
  CHECK(landscape.isCompact());
  CHECK(landscape.columns() == 4);
  CHECK(landscape.cardWidth() == 174);
}

TEST_CASE("LobbyPage puts as many small cards as fit on a small window of an iPad") {
  const LobbyPage window(PageSize(600, 800));
  CHECK(window.isCompact());
  CHECK(window.columns() == 3);
  CHECK(window.cardWidth() == 185);
}

TEST_CASE("LobbyPage keeps one column on a page narrower than a card") {
  const LobbyPage page(PageSize(240, 800));
  CHECK(page.columns() == 1);
  CHECK(page.cardWidth() == 216);
}

TEST_CASE("LobbyPage centers its cards on a page wider than 1240, as the web lobby does") {
  const LobbyPage page(PageSize(1366, 1024));
  CHECK(page.columns() == 4);
  CHECK(page.cardWidth() == 283);
  CHECK(page.sideMargin() == 63 + 24);
}

TEST_CASE("LobbyPage gives every card the proportion of the Alto screen, and leaves the description out of the small ones") {
  CHECK(LobbyPage(IPAD_PORTRAIT).cardShape(160).height() == 331);
  CHECK(LobbyPage(IPAD_LANDSCAPE).cardShape(160).height() == 367);
  CHECK(LobbyPage(IPHONE_PORTRAIT).cardShape(130).height() == 245);
  CHECK(LobbyPage(IPAD_PORTRAIT).cardShape(160).showsDescription());
  CHECK_FALSE(LobbyPage(IPHONE_PORTRAIT).cardShape(130).showsDescription());
}

TEST_CASE("LobbyPage puts the museum and the search in one row on a low page wider than tall, to leave its height to the cards") {
  CHECK(LobbyPage(PageSize(956, 440)).hasItsToolsInARow());
  CHECK(LobbyPage(PageSize(667, 375)).hasItsToolsInARow());
  CHECK_FALSE(LobbyPage(PageSize(440, 956)).hasItsToolsInARow());
  CHECK_FALSE(LobbyPage(PageSize(375, 400)).hasItsToolsInARow());
  CHECK_FALSE(LobbyPage(PageSize(1194, 834)).hasItsToolsInARow());
}
