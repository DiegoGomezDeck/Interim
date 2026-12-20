#ifndef SnapshotReader_hpp
#define SnapshotReader_hpp

#include "snapshot/Snapshot.hpp"
#include "words/WordFIFO.hpp"

#include <string>


class SnapshotReader {
private:
  static const int LONG_WORDS = 4;

  const Snapshot* const _snapshot;
  int                   _next;

public:
  explicit SnapshotReader(const Snapshot* snapshot);

  bool isAtEnd() const;

  unsigned short readWord();

  bool readBool();

  int readInt();

  long long readLong();

  std::string readText();

  void readFIFO(WordFIFO* fifo);

};


#endif
