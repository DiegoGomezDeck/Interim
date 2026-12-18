#ifndef FilePages_hpp
#define FilePages_hpp

#include "disk/DiskPack.hpp"
#include "filesystem/DiskAddress.hpp"


class FilePages {
private:
  const DiskPack* _pack;
  DiskAddress     _current;
  bool            _hasNext;
  int             _pagesLeft;

public:
  FilePages(const DiskPack* pack, const DiskAddress& leader);

  bool hasNext() const;

  DiskAddress next();

};


#endif
