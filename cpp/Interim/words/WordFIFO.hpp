#ifndef WordFIFO_hpp
#define WordFIFO_hpp

#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class WordFIFO {
public:
  static const int CAPACITY = 16;

private:
  unsigned short _words[CAPACITY];
  int            _first;
  int            _count;

  int cell(int place) const;

public:
  WordFIFO();

  bool isEmpty() const;

  bool isFull() const;

  int count() const;

  unsigned short first() const;

  void load(unsigned short word);

  unsigned short take();

  void clear();

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
