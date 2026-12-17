#ifndef EthernetInputState_hpp
#define EthernetInputState_hpp


enum class EthernetInputState {
  RECEIVER_OFF     = 0,
  RECEIVER_WAITING = 1,
  RECEIVING        = 2,
  RECEIVER_DONE    = 3
};


#endif
