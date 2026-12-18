#include "FileWords.hpp"

#include "disk/DiskRecord.hpp"
#include "filesystem/PageLabel.hpp"


FileWords::FileWords(const DiskPack* pack, const DiskAddress& leader) :
  _pack(pack),
  _pages(pack, leader),
  _page(leader),
  _pageWords(0),
  _word(0)
{
  skipReadPages();
}

void FileWords::skipReadPages() {
  while (_word >= _pageWords && _pages.hasNext()) {
    _page      = _pages.next();
    _pageWords = (PageLabel(_pack, _page).nbytes() + 1) / 2;
    _word      = 0;
  }
}

bool FileWords::hasNext() const {
  return _word < _pageWords;
}

unsigned short FileWords::next() {
  const unsigned short word = _pack->read(_page.cylinder(), _page.head(), _page.sector(), DiskRecord::DATA, _word);
  _word++;
  skipReadPages();
  return word;
}
