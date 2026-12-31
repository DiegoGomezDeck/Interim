#include "doctest.h"

#include "dover/PrintedPage.hpp"
#include "fakes/PageSinkSpy.hpp"
#include "session/PageQueue.hpp"

#include <memory>


TEST_CASE("PageQueue keeps the pages an Alto prints on a thread of its own until the host's thread delivers them, in order, each once") {
  PageSinkSpy                        tray;
  PageQueue                          queue;
  const std::unique_ptr<PrintedPage> sheet(new PrintedPage());
  sheet->setWord(0, 0, 1);
  queue.pagePrinted(*sheet);
  sheet->setWord(0, 0, 2);
  queue.pagePrinted(*sheet);
  sheet->setWord(0, 0, 3);
  CHECK(tray.pages() == 0);
  queue.deliverTo(&tray);
  REQUIRE(tray.pages() == 2);
  CHECK(tray.word(0, 0, 0) == 1);
  CHECK(tray.word(1, 0, 0) == 2);
  queue.deliverTo(&tray);
  CHECK(tray.pages() == 2);
}
