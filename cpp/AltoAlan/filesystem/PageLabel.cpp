#include "PageLabel.hpp"

#include "disk/DiskRecord.hpp"


PageLabel::PageLabel(const DiskPack* pack, const DiskAddress& address) :
  _nextRDA(wordOf(pack, address, NEXT_RDA)),
  _nbytes(wordOf(pack, address, NBYTES))
{
}

unsigned short PageLabel::wordOf(const DiskPack* pack, const DiskAddress& address, int word) {
  return pack->read(address.cylinder(), address.head(), address.sector(), DiskRecord::LABEL, word);
}

bool PageLabel::isLast() const {
  return _nextRDA == 0;
}

DiskAddress PageLabel::next() const {
  return DiskAddress::fromRDA(_nextRDA);
}

int PageLabel::nbytes() const {
  return _nbytes;
}
