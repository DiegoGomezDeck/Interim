#ifndef EthernetOutputState_hpp
#define EthernetOutputState_hpp


enum class EthernetOutputState {
  TRANSMITTER_OFF       = 0,
  TRANSMITTER_DEFERRING = 1,
  TRANSMITTING_DATA     = 2,
  TRANSMITTING_CRC      = 3
};


#endif
