#ifndef EthernetPacket_hpp
#define EthernetPacket_hpp

#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class EthernetPacket {
public:
  static const int            MAX_WORDS           = 4096;
  static const unsigned short UNCOMPUTED_CHECKSUM = 0177777;

private:
  unsigned short _words[MAX_WORDS];
  int            _length;

public:
  EthernetPacket();

  int length() const;

  unsigned short word(int index) const;

  void append(unsigned short word);

  void removeLast();

  void clear();

  void copyFrom(const EthernetPacket& packet);

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
