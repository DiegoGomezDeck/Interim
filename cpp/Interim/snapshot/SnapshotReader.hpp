#ifndef SnapshotReader_hpp
#define SnapshotReader_hpp

#include "snapshot/Snapshot.hpp"
#include "words/WordFIFO.hpp"

#include <string>


class SnapshotReader {
private:
  static const int LONG_WORDS   = 4;
  static const int LENGTH_WORDS = 2;
  static const int MAX_DEPTH    = 8;
  static const int NONE         = -1;

  const Snapshot* const _snapshot;
  int                   _entries[MAX_DEPTH];
  int                   _starts[MAX_DEPTH];
  int                   _nexts[MAX_DEPTH];
  int                   _ends[MAX_DEPTH];
  int                   _depth;

  bool isNamed(int entry, const std::string& name) const;

  int lengthOf(int entry) const;

  int contentOf(int entry) const;

  int endOf(int entry) const;

  int entryNamed(const std::string& name) const;

  int entryNamed(const std::string& name, int first, int end) const;

  std::string nameOf(int entry) const;

  std::string path() const;

  void open(const std::string& name);

  void close();

public:
  explicit SnapshotReader(const Snapshot* snapshot);

  bool isAtEnd() const;

  bool has(const std::string& name) const;

  void openSection(const std::string& name);

  void closeSection();

  void openBlock(const std::string& name, int words);

  unsigned short nextWord(unsigned short current);

  bool nextBool(bool current);

  void closeBlock();

  unsigned short readWord(const std::string& name, unsigned short current);

  bool readBool(const std::string& name, bool current);

  int readInt(const std::string& name, int current);

  long long readLong(const std::string& name, long long current);

  std::string readText(const std::string& name, const std::string& current);

  void readFIFO(const std::string& name, WordFIFO* fifo);

  unsigned short readWord();

  bool readBool();

  int readInt();

  long long readLong();

  std::string readText();

  void readFIFO(WordFIFO* fifo);

};


#endif
