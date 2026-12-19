#ifndef FilePages_hpp
#define FilePages_hpp

#include "disk/DiskAddress.hpp"
#include "disk/DiskPack.hpp"


class FilePages {
private:
  const DiskPack* _pack;
  int             _currentVDA;
  bool            _hasNext;
  int             _pagesLeft;

  DiskAddress current() const;

public:
  FilePages(const DiskPack* pack, const DiskAddress& leader);

  bool hasNext() const;

  DiskAddress next();

};


#endif
