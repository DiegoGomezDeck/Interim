#ifndef SnapshotWriter_hpp
#define SnapshotWriter_hpp

#include "snapshot/Snapshot.hpp"
#include "words/WordFIFO.hpp"

#include <string>


class SnapshotWriter {
private:
  static const int LONG_WORDS = 4;

  Snapshot* const _snapshot;

public:
  explicit SnapshotWriter(Snapshot* snapshot);

  void writeWord(unsigned short word);

  void writeBool(bool flag);

  void writeInt(int value);

  void writeLong(long long value);

  void writeText(const std::string& text);

  void writeFIFO(const WordFIFO& fifo);

};


#endif
