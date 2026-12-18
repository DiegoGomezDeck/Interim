#ifndef AltoFile_hpp
#define AltoFile_hpp

#include "disk/DiskPack.hpp"
#include "filesystem/DiskAddress.hpp"
#include "filesystem/LeaderPage.hpp"


class AltoFile {
private:
  static const int PAGE_BYTES = 512;

  const DiskPack*   _pack;
  const DiskAddress _leader;

public:
  AltoFile(const DiskPack* pack, const DiskAddress& leader);

  DiskAddress leader() const;

  LeaderPage leaderPage() const;

  int length() const;

};


#endif
