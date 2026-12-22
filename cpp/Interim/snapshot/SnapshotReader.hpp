#ifndef SnapshotReader_hpp
#define SnapshotReader_hpp

#include "snapshot/Snapshot.hpp"
#include "words/WordFIFO.hpp"

#include <string>


class SnapshotReader {
private:
  static const int LONG_WORDS   = 4;
  static const int LENGTH_WORDS = 2;
  static const int NONE         = -1;

  const Snapshot* const _snapshot;
  int                   _next;

  bool isNamed(int entry, const std::string& name) const;

  int lengthOf(int entry) const;

  int contentOf(int entry) const;

  int endOf(int entry) const;

  int entryNamed(const std::string& name) const;

  int entryNamed(const std::string& name, int first, int end) const;

public:
  explicit SnapshotReader(const Snapshot* snapshot);

  bool isAtEnd() const;

  unsigned short readWord(const std::string& name, unsigned short current);

  bool readBool(const std::string& name, bool current);

  int readInt(const std::string& name, int current);

  long long readLong(const std::string& name, long long current);

  unsigned short readWord();

  bool readBool();

  int readInt();

  long long readLong();

  std::string readText();

  void readFIFO(WordFIFO* fifo);

};


#endif
