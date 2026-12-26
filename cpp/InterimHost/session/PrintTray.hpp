#ifndef PrintTray_hpp
#define PrintTray_hpp

#include "Run.hpp"
#include "dover/PageSink.hpp"
#include "dover/PrintedPage.hpp"
#include "session/PrintTrayListener.hpp"

#include <memory>
#include <vector>


class PrintTray : public PageSink {
private:
  PrintTrayListener* const                  _listener;
  std::vector<std::unique_ptr<PrintedPage>> _pages;

public:
  explicit PrintTray(PrintTrayListener* listener);

  PrintTray(const PrintTray&) = delete;

  PrintTray& operator=(const PrintTray&) = delete;

  void pagePrinted(const PrintedPage& page) override;

  void putBack(const PrintedPage& page);

  int pages() const;

  const PrintedPage& page(int index) const;

  std::vector<const PrintedPage*> sheetsPrintedBy(const Run& run) const;

};


#endif
