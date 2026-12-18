#ifndef PageLabel_hpp
#define PageLabel_hpp

#include "disk/DiskPack.hpp"
#include "filesystem/DiskAddress.hpp"


class PageLabel {
private:
  static const int NEXT_RDA = 0;
  static const int NBYTES   = 3;

  const unsigned short _nextRDA;
  const int            _nbytes;

  static unsigned short wordOf(const DiskPack* pack, const DiskAddress& address, int word);

public:
  PageLabel(const DiskPack* pack, const DiskAddress& address);

  bool isLast() const;

  DiskAddress next() const;

  int nbytes() const;

};


#endif
