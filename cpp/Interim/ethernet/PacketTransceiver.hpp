#ifndef PacketTransceiver_hpp
#define PacketTransceiver_hpp

#include "ethernet/EthernetPacket.hpp"
#include "ethernet/EthernetPacketArrival.hpp"
#include "ethernet/EthernetTransceiver.hpp"
#include "ethernet/EthernetTransceiverObserver.hpp"
#include "ethernet/NoPacketEncapsulation.hpp"
#include "ethernet/PacketEncapsulation.hpp"
#include "ethernet/PacketWordArrival.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "timing/ScheduledEvents.hpp"
#include "timing/Scheduler.hpp"


class PacketTransceiver : public EthernetTransceiver {
private:
  Scheduler* const             _scheduler;
  NoPacketEncapsulation        _noEncapsulation;
  PacketEncapsulation*         _encapsulation;
  EthernetTransceiverObserver* _observer;
  EthernetPacketArrival        _packetArrival;
  PacketWordArrival            _wordArrival;
  EthernetPacket               _outgoingPacket;
  EthernetPacket               _incomingPacket;
  int                          _incomingWord;
  bool                         _carrier;

public:
  explicit PacketTransceiver(Scheduler* scheduler);

  void attach(EthernetTransceiverObserver* observer);

  void connect(PacketEncapsulation* encapsulation);

  void addEventsTo(ScheduledEvents* events);

  bool carrier() const;

  void transmit(unsigned short word);

  void endTransmission();

  void abortTransmission();

  void packetArrived(const EthernetPacket& packet);

  void wordArrived();

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
