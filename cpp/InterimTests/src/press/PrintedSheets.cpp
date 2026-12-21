#include "PrintedSheets.hpp"


PrintedSheets::PrintedSheets() :
  _sheets()
{
}

void PrintedSheets::pagePrinted(const PrintedPage& page) {
  _sheets.push_back(PrintedSheet(page));
}

int PrintedSheets::count() const {
  return (int) _sheets.size();
}

const PrintedSheet& PrintedSheets::sheet(int index) const {
  return _sheets.at((size_t) index);
}
