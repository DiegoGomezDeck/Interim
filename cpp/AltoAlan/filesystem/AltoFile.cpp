#include "AltoFile.hpp"

#include "filesystem/FilePages.hpp"
#include "filesystem/PageLabel.hpp"


AltoFile::AltoFile(const DiskPack* pack, const DiskAddress& leader) :
  _pack(pack),
  _leader(leader)
{
}

DiskAddress AltoFile::leader() const {
  return _leader;
}

LeaderPage AltoFile::leaderPage() const {
  return LeaderPage(_pack, _leader);
}

int AltoFile::length() const {
  int       length = 0;
  FilePages pages(_pack, _leader);
  while (pages.hasNext()) {
    const PageLabel label(_pack, pages.next());
    length += label.isLast() ? label.nbytes() : PAGE_BYTES;
  }
  return length;
}
