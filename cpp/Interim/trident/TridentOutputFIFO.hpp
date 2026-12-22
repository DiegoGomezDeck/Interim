#ifndef TridentOutputFIFO_hpp
#define TridentOutputFIFO_hpp

#include "memory/WordFIFO.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class TridentOutputFIFO {
private:
  static const unsigned short TAG  = 1;
  static const unsigned short DATA = 0;

  WordFIFO _words;
  WordFIFO _tagBits;

  void load(unsigned short word, unsigned short tagBit);

public:
  TridentOutputFIFO();

  bool isEmpty() const;

  int count() const;

  bool isTag() const;

  void loadTag(unsigned short word);

  void loadData(unsigned short word);

  unsigned short take();

  void clear();

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
