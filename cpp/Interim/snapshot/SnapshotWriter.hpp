#ifndef SnapshotWriter_hpp
#define SnapshotWriter_hpp

#include "snapshot/Snapshot.hpp"
#include "words/WordFIFO.hpp"

#include <string>


class SnapshotWriter {
private:
  static const int LONG_WORDS   = 4;
  static const int LENGTH_WORDS = 2;
  static const int MAX_DEPTH    = 8;

  Snapshot* const _snapshot;
  int             _contents[MAX_DEPTH];
  int             _depth;

  void open(const std::string& name);

  void close();

public:
  explicit SnapshotWriter(Snapshot* snapshot);

  void openSection(const std::string& name);

  void closeSection();

  void writeWord(const std::string& name, unsigned short word);

  void writeBool(const std::string& name, bool flag);

  void writeInt(const std::string& name, int value);

  void writeLong(const std::string& name, long long value);

  void writeWord(unsigned short word);

  void writeBool(bool flag);

  void writeInt(int value);

  void writeLong(long long value);

  void writeText(const std::string& text);

  void writeFIFO(const WordFIFO& fifo);

};


#endif
