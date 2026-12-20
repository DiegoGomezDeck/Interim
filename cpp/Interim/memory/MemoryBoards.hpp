#ifndef MemoryBoards_hpp
#define MemoryBoards_hpp

#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class MemoryBoards {
private:
  static const int WORDS             = 01000000;
  static const int DOUBLE_WORD_SHIFT = 1;
  static const int ODD_WORD          = 1;

  unsigned short _words[WORDS];
  unsigned short _checkBits[WORDS >> DOUBLE_WORD_SHIFT];

public:
  MemoryBoards();

  unsigned short read(int address) const;

  void write(int address, unsigned short word);

  unsigned int readDoubleWord(int address) const;

  void writeDoubleWord(int address, unsigned int doubleWord, unsigned short checkBits);

  unsigned short readCheckBits(int address) const;

  void writeCheckBits(int address, unsigned short checkBits);

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
