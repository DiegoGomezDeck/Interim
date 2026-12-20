#include "HashedSheets.hpp"

#include "dover/ContrAltoPageRaster.hpp"
#include "platform/SHA256.hpp"


HashedSheets::HashedSheets(const CycleClock* clock, int rowsLater) :
  _clock(clock),
  _rowsLater(rowsLater),
  _sha256s(),
  _cycles()
{
}

void HashedSheets::pagePrinted(const PrintedPage& page) {
  _sha256s.push_back(SHA256::hexOf(ContrAltoPageRaster::bytesOf(page, _rowsLater)));
  _cycles.push_back(_clock->cycles());
}

int HashedSheets::count() const {
  return (int) _sha256s.size();
}

const std::string& HashedSheets::sha256(int sheet) const {
  return _sha256s.at((size_t) sheet);
}

long long HashedSheets::cycle(int sheet) const {
  return _cycles.at((size_t) sheet);
}
