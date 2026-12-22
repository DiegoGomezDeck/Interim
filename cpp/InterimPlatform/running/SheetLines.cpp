#include "SheetLines.hpp"


SheetLines::SheetLines(std::ostream& out) :
  _out(out),
  _sheets(0)
{
}

void SheetLines::pagePrinted(const PrintedPage&) {
  _sheets++;
  _out << "printed sheet " << _sheets << "\n" << std::flush;
}
