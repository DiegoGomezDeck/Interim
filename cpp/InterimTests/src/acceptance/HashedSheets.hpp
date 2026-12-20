#ifndef HashedSheets_hpp
#define HashedSheets_hpp

#include "dover/PageSink.hpp"
#include "dover/PrintedPage.hpp"
#include "timing/CycleClock.hpp"

#include <string>
#include <vector>


class HashedSheets : public PageSink {
private:
  const CycleClock* const  _clock;
  const int                _rowsLater;
  std::vector<std::string> _sha256s;
  std::vector<long long>   _cycles;

public:
  HashedSheets(const CycleClock* clock, int rowsLater);

  void pagePrinted(const PrintedPage& page) override;

  int count() const;

  const std::string& sha256(int sheet) const;

  long long cycle(int sheet) const;

};


#endif
