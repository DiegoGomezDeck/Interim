#ifndef PacketWordArrival_hpp
#define PacketWordArrival_hpp

#include "timing/ScheduledEvent.hpp"

class PacketTransceiver;


class PacketWordArrival : public ScheduledEvent {
private:
  PacketTransceiver* _transceiver;

public:
  PacketWordArrival();

  void connect(PacketTransceiver* transceiver);

  void fire(long long skew);

};


#endif
