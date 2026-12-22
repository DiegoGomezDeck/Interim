#include "PrintedSheets.hpp"


PrintedSheets::PrintedSheets(const CycleClock* clock) :
  _clock(clock),
  _sheets(),
  _cycles()
{
}

void PrintedSheets::pagePrinted(const PrintedPage& page) {
  _sheets.push_back(PrintedSheet(page));
  _cycles.push_back(_clock->cycles());
}

int PrintedSheets::count() const {
  return (int) _sheets.size();
}

const PrintedSheet& PrintedSheets::sheet(int index) const {
  return _sheets.at((size_t) index);
}

long long PrintedSheets::cycle(int index) const {
  return _cycles.at((size_t) index);
}
