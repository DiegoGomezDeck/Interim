#include "FilePages.hpp"

#include "filesystem/PageLabel.hpp"


FilePages::FilePages(const DiskPack* pack, const DiskAddress& leader) :
  _pack(pack),
  _current(leader),
  _hasNext(!PageLabel(pack, leader).isLast()),
  _pagesLeft(pack->cylinders() * DiskAddress::CYLINDER_PAGES)
{
}

bool FilePages::hasNext() const {
  return _hasNext && _pagesLeft > 0;
}

DiskAddress FilePages::next() {
  _current = PageLabel(_pack, _current).next();
  _hasNext = !PageLabel(_pack, _current).isLast();
  _pagesLeft--;
  return _current;
}
