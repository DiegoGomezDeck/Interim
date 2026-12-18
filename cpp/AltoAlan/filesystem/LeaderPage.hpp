#ifndef LeaderPage_hpp
#define LeaderPage_hpp

#include "disk/DiskPack.hpp"
#include "filesystem/AltoTime.hpp"
#include "filesystem/DiskAddress.hpp"


class LeaderPage {
private:
  static const int CREATED_HIGH = 0;
  static const int CREATED_LOW  = 1;
  static const int WRITTEN_HIGH = 2;
  static const int WRITTEN_LOW  = 3;
  static const int NAME         = 6;
  static const int BYTE_BITS    = 8;
  static const int BYTE_MASK    = 0xFF;
  static const int DOT          = '.';

  const DiskPack*   _pack;
  const DiskAddress _address;

  unsigned short dataWord(int word) const;

  int nameByte(int index) const;

  int bcplLength() const;

  bool endsInDot() const;

public:
  LeaderPage(const DiskPack* pack, const DiskAddress& address);

  AltoTime created() const;

  AltoTime written() const;

  int nameLength() const;

  int nameCharacter(int index) const;

};


#endif
