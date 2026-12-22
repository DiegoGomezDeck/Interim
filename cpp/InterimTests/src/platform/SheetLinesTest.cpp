#include "doctest.h"

#include "dover/PrintedPage.hpp"
#include "running/SheetLines.hpp"

#include <memory>
#include <sstream>


TEST_CASE("SheetLines writes a line for each sheet the Dover prints, with its number") {
  const std::unique_ptr<PrintedPage> sheet(new PrintedPage());
  std::ostringstream                 out;
  SheetLines                         lines(out);
  lines.pagePrinted(*sheet);
  CHECK(out.str() == "printed sheet 1\n");
  lines.pagePrinted(*sheet);
  CHECK(out.str() == "printed sheet 1\nprinted sheet 2\n");
}
