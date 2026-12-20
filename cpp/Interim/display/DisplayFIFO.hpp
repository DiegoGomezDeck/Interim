#ifndef DisplayFIFO_hpp
#define DisplayFIFO_hpp

#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "words/WordFIFO.hpp"


class DisplayFIFO {
private:
  static const int FULL_WORDS = 12;

  WordFIFO _words;

public:
  DisplayFIFO();

  bool isEmpty() const;

  bool isFull() const;

  void load(unsigned short word);

  unsigned short take();

  void clear();

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
