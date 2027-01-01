#ifndef EthernetController_hpp
#define EthernetController_hpp

#include "cpu/EthernetInterface.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "display/MRTWakeupObserver.hpp"
#include "ethernet/EthernetCarrierSense.hpp"
#include "ethernet/EthernetCountdownWakeup.hpp"
#include "ethernet/EthernetWordTransmission.hpp"
#include "ethernet/EthernetInputState.hpp"
#include "ethernet/EthernetOutputState.hpp"
#include "ethernet/EthernetPacket.hpp"
#include "ethernet/EthernetPacketEnd.hpp"
#include "ethernet/EthernetTiming.hpp"
#include "ethernet/EthernetTransceiver.hpp"
#include "ethernet/EthernetTransceiverSignals.hpp"
#include "ethernet/NoEthernetTransceiverObserver.hpp"
#include "ethernet/PacketEncapsulation.hpp"
#include "ethernet/PacketTransceiver.hpp"
#include "memory/WordFIFO.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "timing/Scheduler.hpp"


class EthernetController : public EthernetInterface {
private:
  static const int            UNDRIVEN_BUS_0_TO_7  = 0177400;
  static const int            IOCMD_BITS           = 3;
  static const int            FIFO_FULL_FOR_OUTPUT = 15;
  static const int            FIFO_FULL_FOR_INPUT  = 15;
  static const int            FIFO_WAKEUP_WORDS    = 2;
  static const unsigned short STATUS_ALWAYS_SET    = 0177700;
  static const unsigned short NO_DATA_LATE         = 040;
  static const unsigned short NO_COLLISION         = 020;
  static const unsigned short NO_BAD_CRC           = 010;
  static const unsigned short IOCMD_STATUS         = 06;
  static const int            IOCMD_STATUS_SHIFT   = 1;
  static const unsigned short COMPLETE             = 01;

  Scheduler* const              _scheduler;
  PriorityEncoder* const        _wakeups;
  int                           _hostAddress;
  EthernetWordTransmission      _transmission;
  EthernetCarrierSense          _carrierSense;
  PacketTransceiver             _packetTransceiver;
  EthernetTransceiver*          _transceiver;
  EthernetTransceiverSignals    _transceiverSignals;
  NoEthernetTransceiverObserver _noTransceiverObserver;
  EthernetCountdownWakeup       _countdownWakeupObserver;
  EthernetInputState            _inputState;
  EthernetOutputState           _outputState;
  EthernetPacketEnd             _packetEnd;
  bool                          _inGone;
  bool                          _outGone;
  int                           _iocmd;
  bool                          _outputBusy;
  bool                          _inputBusy;
  bool                          _countdownWakeup;
  bool                          _endOfTransmission;
  bool                          _collision;
  bool                          _dataLate;
  bool                          _writeLatchFull;
  unsigned short                _writeLatch;
  WordFIFO                      _fifo;

  bool isBusy() const;

  bool inputDataReady() const;

  void startTransmitting();

  bool isTransmitting() const;

  bool isReadyToTransmit() const;

  bool isFIFOFullForOutput() const;

  void endOutput();

  void latchIncomingWord(unsigned short word);

  void writeLatchToFIFO();

  void endInput(EthernetPacketEnd end);

  void goInputGone();

  void wakeEther();

  void removeDataWakeup();

public:
  EthernetController(Scheduler* scheduler, PriorityEncoder* wakeups, int hostAddress);

  void reset();

  void connectHostInterface(PacketEncapsulation* hostInterface);

  void connectTransceiver(EthernetTransceiver* transceiver);

  void registerEvents();

  void carrierStarted();

  void wordReceived(unsigned short word);

  void carrierEnded(EthernetPacketEnd end);

  void collisionDetected();

  unsigned short rsnf() const;

  void startf(unsigned short bus);

  int iocmd() const;

  unsigned short status() const;

  bool dataLate() const;

  bool collision() const;

  bool operationDone() const;

  bool post() const;

  bool fifoEmpty() const;

  void resetInterface();

  unsigned short lookInputFIFO() const;

  unsigned short readInputFIFO();

  void writeOutputFIFO(unsigned short word);

  void startOutput();

  void endTransmission();

  void senseCarrier();

  void transmitWord();

  void startInput();

  void enableCountdownWakeup();

  MRTWakeupObserver* mrtWakeupObserver();

  void mrtWakeup();

  void etherRunning();

  void blockEther();

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
