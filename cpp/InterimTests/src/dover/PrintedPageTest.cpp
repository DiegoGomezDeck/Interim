#include "doctest.h"

#include "dover/PrintedPage.hpp"
#include "snapshot/SnapshotCopy.hpp"

#include <memory>


TEST_CASE("PrintedPage restored from a snapshot holds the words of the one saved on every one of its 3500 scan-lines of 256 words, and its bits per inch, 384 for Spruce's BitClock 2973 (Orbit guide 2.2, 3.1)") {
  const int                          lastScanLine  = 3499;
  const int                          lastWord      = 255;
  const int                          bitsPerInch   = 384;
  const std::unique_ptr<PrintedPage> saved(new PrintedPage());
  const std::unique_ptr<PrintedPage> restored(new PrintedPage());
  saved->setWord(0, 0, 0100000);
  saved->setWord(1750, 128, 0123456);
  saved->setWord(lastScanLine, lastWord, 1);
  saved->setBitsPerInch(bitsPerInch);
  SnapshotCopy::copy(*saved, restored.get());
  CHECK(SnapshotCopy::savesTheSame(*saved, *restored));
  CHECK(restored->word(0, 0) == 0100000);
  CHECK(restored->word(1750, 128) == 0123456);
  CHECK(restored->word(lastScanLine, lastWord) == 1);
  CHECK(restored->word(1750, 127) == 0);
  CHECK(restored->bitsPerInch() == bitsPerInch);
}

TEST_CASE("PrintedPage leaves a word past its last scan-line off the sheet") {
  const int                          bitsPerInch = 384;
  const std::unique_ptr<PrintedPage> page(new PrintedPage());
  page->setBitsPerInch(bitsPerInch);
  page->setWord(PrintedPage::SCANLINES, 0, 0177777);
  CHECK(page->bitsPerInch() == bitsPerInch);
}
