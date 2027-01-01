#ifndef EthernetCableEvent_hpp
#define EthernetCableEvent_hpp


enum class EthernetCableEvent {
  SIGNAL_STARTED = 0,
  SIGNAL_ENDED   = 1,
  PACKET_STARTED = 2,
  PACKET_WORD    = 3,
  PACKET_ENDED   = 4,
  SIGNAL_CUT     = 5
};


#endif
