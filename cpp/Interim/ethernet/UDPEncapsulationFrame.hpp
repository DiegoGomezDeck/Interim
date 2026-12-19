#ifndef UDPEncapsulationFrame_hpp
#define UDPEncapsulationFrame_hpp

#include "ethernet/EthernetPacket.hpp"


class UDPEncapsulationFrame {
public:
  static const int CONTRALTO_PORT = 42424;

private:
  static const int LENGTH_BYTES = 2;
  static const int MIN_BYTES    = 4;
  static const int MAX_BYTES    = LENGTH_BYTES + 2 * EthernetPacket::MAX_WORDS;
  static const int BYTE_BITS    = 8;
  static const int BYTE_MASK    = 0xFF;

  int _bytes[MAX_BYTES];
  int _length;

  void appendWord(unsigned short word);

  unsigned short wordAt(int index) const;

  int packetLength() const;

public:
  UDPEncapsulationFrame();

  int length() const;

  int byteAt(int index) const;

  void clear();

  void appendByte(int value);

  void encode(const EthernetPacket& packet);

  bool holdsPacket() const;

  void decodeInto(EthernetPacket* packet) const;

};


#endif
