#include "SysDir.hpp"

#include "filesystem/DiskAddress.hpp"


const Word16Field SysDir::TYPE   = Word16Field(10, 6);
const Word16Field SysDir::LENGTH = Word16Field( 0, 10);

SysDir::SysDir(const DiskPack* pack) :
  _pack(pack),
  _words(pack, DiskAddress::fromVDA(LEADER_VDA)),
  _hasNext(false),
  _isAtEnd(false),
  _nextLeaderVDA(0)
{
  findNextFile();
}

void SysDir::findNextFile() {
  _hasNext = false;
  while (!_hasNext && !_isAtEnd && _words.hasNext()) {
    readEntry();
  }
}

void SysDir::readEntry() {
  const unsigned short header = _words.next();
  const int            length = LENGTH.extractFrom(header);
  _isAtEnd                    = length == 0;
  for (int word = 1; word < length && _words.hasNext(); word++) {
    const unsigned short value = _words.next();
    if (word == LEADER_VDA_WORD) {
      _nextLeaderVDA = value;
      _hasNext       = TYPE.extractFrom(header) == FILE_TYPE;
    }
  }
}

bool SysDir::hasNext() const {
  return _hasNext;
}

AltoFile SysDir::next() {
  const AltoFile file(_pack, DiskAddress::fromVDA(_nextLeaderVDA));
  findNextFile();
  return file;
}
