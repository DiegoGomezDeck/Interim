#ifndef EthernetPacketWords_hpp
#define EthernetPacketWords_hpp

#include "ethernet/EthernetPacket.hpp"

#include <vector>


class EthernetPacketWords {
public:
  static std::vector<unsigned short> of(const EthernetPacket& packet) {
    std::vector<unsigned short> words;
    for (int index = 0; index < packet.length(); index++) {
      words.push_back(packet.word(index));
    }
    return words;
  }

  static EthernetPacket packetOf(const std::vector<unsigned short>& words) {
    EthernetPacket packet;
    for (const unsigned short word : words) {
      packet.append(word);
    }
    return packet;
  }

};


#endif
