#ifndef PrintedSheets_hpp
#define PrintedSheets_hpp

#include "dover/PageSink.hpp"
#include "dover/PrintedPage.hpp"
#include "press/PrintedSheet.hpp"
#include "timing/CycleClock.hpp"

#include <vector>


class PrintedSheets : public PageSink {
private:
  const CycleClock* const   _clock;
  std::vector<PrintedSheet> _sheets;
  std::vector<long long>    _cycles;

public:
  explicit PrintedSheets(const CycleClock* clock);

  void pagePrinted(const PrintedPage& page) override;

  int count() const;

  const PrintedSheet& sheet(int index) const;

  long long cycle(int index) const;

};


#endif
