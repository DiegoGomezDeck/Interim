#ifndef MouseMoves_hpp
#define MouseMoves_hpp

#include "input/RingIndex.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class MouseMoves {
public:
  static const int CAPACITY = 64;

private:
  int       _dxs[CAPACITY];
  int       _dys[CAPACITY];
  RingIndex _ring;

  void addToLast(int dx, int dy);

public:
  MouseMoves();

  bool isEmpty() const;

  void add(int dx, int dy);

  int firstDX() const;

  int firstDY() const;

  void removeFirst();

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
