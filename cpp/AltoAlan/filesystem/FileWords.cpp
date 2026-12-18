#include "FileWords.hpp"

#include "disk/DiskRecord.hpp"
#include "filesystem/PageLabel.hpp"


FileWords::FileWords(const DiskPack* pack, const DiskAddress& leader) :
  _pack(pack),
  _pages(pack, leader),
  _pageVDA(leader.vda()),
  _pageWords(0),
  _word(0)
{
  skipReadPages();
}

DiskAddress FileWords::page() const {
  return DiskAddress::fromVDA(_pageVDA);
}

void FileWords::skipReadPages() {
  while (_word >= _pageWords && _pages.hasNext()) {
    _pageVDA   = _pages.next().vda();
    _pageWords = (PageLabel(_pack, page()).nbytes() + 1) / 2;
    _word      = 0;
  }
}

bool FileWords::hasNext() const {
  return _word < _pageWords;
}

unsigned short FileWords::next() {
  const DiskAddress    address = page();
  const unsigned short word    = _pack->read(address.cylinder(), address.head(), address.sector(), DiskRecord::DATA, _word);
  _word++;
  skipReadPages();
  return word;
}
