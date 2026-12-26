#include "doctest.h"

#include "RunJSON.hpp"
#include "dover/PrintedPage.hpp"
#include "session/PrintTray.hpp"
#include "session/PrintTrayListener.hpp"

#include <memory>
#include <vector>


class PrintTrayListenerSpy : public PrintTrayListener {
public:
  std::vector<int> pagesWhenTold;

  PrintTrayListenerSpy() :
    pagesWhenTold()
  {
  }

  void pagePrinted(const PrintTray& tray) override {
    pagesWhenTold.push_back(tray.pages());
  }

};

TEST_CASE("PrintTray keeps every PrintedPage the Alto delivers, in order, and tells its listener once per page, as the Dover stacks its sheets in its output hopper") {
  PrintTrayListenerSpy         listener;
  PrintTray                    tray(&listener);
  std::unique_ptr<PrintedPage> sheet(new PrintedPage());
  CHECK(tray.pages() == 0);
  sheet->setWord(0, 0, 1);
  tray.pagePrinted(*sheet);
  sheet->setWord(0, 0, 2);
  tray.pagePrinted(*sheet);
  sheet->setWord(0, 0, 3);
  REQUIRE(tray.pages() == 2);
  CHECK(tray.page(0).word(0, 0) == 1);
  CHECK(tray.page(1).word(0, 0) == 2);
  CHECK(listener.pagesWhenTold == std::vector<int>({ 1, 2 }));
}

TEST_CASE("PrintTray gives its sheets as one picks them up: with a Dover the last one printed first, for Spruce prints the last page first, and with a HyType as they were typed") {
  PrintTrayListenerSpy               listener;
  PrintTray                          tray(&listener);
  const std::unique_ptr<PrintedPage> sheet(new PrintedPage());
  tray.pagePrinted(*sheet);
  tray.pagePrinted(*sheet);
  CHECK(tray.sheetsPrintedBy(RunJSON::read("spruce-print.json", "{\"printer\": \"dover\", \"drive0\": null}")) == std::vector<const PrintedPage*>({ &tray.page(1), &tray.page(0) }));
  CHECK(tray.sheetsPrintedBy(RunJSON::read("gypsy.json", "{\"utilityPort\": \"hytype\", \"drive0\": null}")) == std::vector<const PrintedPage*>({ &tray.page(0), &tray.page(1) }));
}

TEST_CASE("PrintTray takes back a sheet printed before, after those it has, without telling its listener, as nothing is printed then") {
  PrintTrayListenerSpy               listener;
  PrintTray                          tray(&listener);
  const std::unique_ptr<PrintedPage> sheet(new PrintedPage());
  sheet->setWord(0, 0, 1);
  tray.putBack(*sheet);
  sheet->setWord(0, 0, 2);
  tray.putBack(*sheet);
  REQUIRE(tray.pages() == 2);
  CHECK(tray.page(0).word(0, 0) == 1);
  CHECK(tray.page(1).word(0, 0) == 2);
  CHECK(listener.pagesWhenTold.empty());
}
