#ifndef FileWords_hpp
#define FileWords_hpp

#include "disk/DiskPack.hpp"
#include "filesystem/DiskAddress.hpp"
#include "filesystem/FilePages.hpp"


class FileWords {
private:
  const DiskPack* _pack;
  FilePages       _pages;
  int             _pageVDA;
  int             _pageWords;
  int             _word;

  DiskAddress page() const;

  void skipReadPages();

public:
  FileWords(const DiskPack* pack, const DiskAddress& leader);

  bool hasNext() const;

  unsigned short next();

};


#endif
