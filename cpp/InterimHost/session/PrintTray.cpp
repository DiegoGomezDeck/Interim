#include "PrintTray.hpp"

#include "SharedConversions.hpp"


PrintTray::PrintTray(PrintTrayListener* listener) :
  _listener(listener),
  _pages()
{
}

PrintTray::~PrintTray() {
  for (PrintedPage* const page : _pages) {
    delete page;
  }
}

void PrintTray::pagePrinted(const PrintedPage& page) {
  putBack(page);
  _listener->pagePrinted(*this);
}

void PrintTray::putBack(const PrintedPage& page) {
  _pages.push_back(new PrintedPage(page));
}

int PrintTray::pages() const {
  return SharedConversions::toInt(_pages.size());
}

const PrintedPage& PrintTray::page(int index) const {
  return *_pages[SharedConversions::toIndex(index)];
}

std::vector<const PrintedPage*> PrintTray::sheetsPrintedBy(const Run& run) const {
  std::vector<const PrintedPage*> sheets;
  for (const PrintedPage* const page : _pages) {
    sheets.insert(run.lastSheetOnTop() ? sheets.begin() : sheets.end(), page);
  }
  return sheets;
}
