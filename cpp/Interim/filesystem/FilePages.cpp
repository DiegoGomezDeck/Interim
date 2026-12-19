#include "FilePages.hpp"

#include "filesystem/PageLabel.hpp"


FilePages::FilePages(const DiskPack* pack, const DiskAddress& leader) :
  _pack(pack),
  _currentVDA(leader.vda()),
  _hasNext(!PageLabel(pack, leader).isLast()),
  _pagesLeft(pack->cylinders() * DiskAddress::CYLINDER_PAGES)
{
}

DiskAddress FilePages::current() const {
  return DiskAddress::fromVDA(_currentVDA);
}

bool FilePages::hasNext() const {
  return _hasNext && _pagesLeft > 0;
}

DiskAddress FilePages::next() {
  _currentVDA = PageLabel(_pack, current()).next().vda();
  _hasNext    = !PageLabel(_pack, current()).isLast();
  _pagesLeft--;
  return current();
}
