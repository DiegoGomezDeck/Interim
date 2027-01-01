#ifndef EthernetPacketEnd_hpp
#define EthernetPacketEnd_hpp


enum class EthernetPacketEnd {
  WHOLE      = 0,
  BAD_CRC    = 1,
  INCOMPLETE = 2
};


#endif
