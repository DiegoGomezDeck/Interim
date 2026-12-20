#ifndef EthernetController_hpp
#define EthernetController_hpp

#include "cpu/EthernetInterface.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "display/MRTWakeupObserver.hpp"
#include "ethernet/EthernetCountdownWakeup.hpp"
#include "ethernet/EthernetFIFOTransmission.hpp"
#include "ethernet/EthernetInputPoll.hpp"
#include "ethernet/EthernetInputState.hpp"
#include "ethernet/EthernetPacket.hpp"
#include "ethernet/EthernetPacketArrival.hpp"
#include "ethernet/EthernetTransceiver.hpp"
#include "ethernet/PacketEncapsulation.hpp"
#include "ethernet/PacketTransceiver.hpp"
#include "timing/AltoTiming.hpp"
#include "timing/Scheduler.hpp"
#include "words/WordFIFO.hpp"


class EthernetController : public EthernetInterface {
private:
  static const int            UNDRIVEN_BUS_0_TO_7      = 0177400;
  static const int            IOCMD_BITS               = 3;
  static const int            FIFO_FULL_FOR_OUTPUT     = 15;
  static const int            FIFO_FULL_FOR_INPUT      = 15;
  static const int            FIFO_WAKEUP_WORDS        = 2;
  static const int            BIT_CYCLES               = 2;
  static const int            WORD_BITS                = 16;
  static const long long      WORD_NANOSECONDS         = BIT_CYCLES * WORD_BITS * AltoTiming::CYCLE_NANOSECONDS;
  static const long long      INPUT_POLL_NANOSECONDS   = 5400;
  static const unsigned short UNCOMPUTED_CHECKSUM      = 0177777;
  static const unsigned short STATUS_ALWAYS_SET        = 0177700;
  static const unsigned short NO_DATA_LATE             = 040;
  static const unsigned short NO_COLLISION             = 020;
  static const unsigned short NO_BAD_CRC               = 010;
  static const unsigned short IOCMD_STATUS             = 06;
  static const int            IOCMD_STATUS_SHIFT       = 1;
  static const unsigned short COMPLETE                 = 01;

  Scheduler* const         _scheduler;
  PriorityEncoder* const   _wakeups;
  const int                _hostAddress;
  EthernetFIFOTransmission _transmission;
  PacketTransceiver        _packetTransceiver;
  EthernetTransceiver*     _transceiver;
  EthernetPacketArrival    _packetArrival;
  EthernetInputPoll        _inputPoll;
  EthernetCountdownWakeup  _countdownWakeupObserver;
  EthernetInputState       _inputState;
  EthernetPacket           _incomingPacket;
  int                      _incomingWord;
  bool                     _inputPollActive;
  bool                     _inGone;
  bool                     _outGone;
  int                      _iocmd;
  bool                     _outputBusy;
  bool                     _inputBusy;
  bool                     _countdownWakeup;
  bool                     _endOfTransmission;
  bool                     _transmitting;
  bool                     _checksumTransmitted;
  bool                     _dataLate;
  bool                     _writeLatchFull;
  unsigned short           _writeLatch;
  WordFIFO                 _fifo;

  bool isBusy() const;

  bool inputDataReady() const;

  void startTransmitting();

  bool isReadyToTransmit() const;

  void endOutput();

  void receiveWord();

  void latchIncomingWord(unsigned short word);

  void writeLatchToFIFO();

  unsigned short nextIncomingWord();

  bool isIncomingPacketDone() const;

  void endInput();

  void goInputGone();

  void wakeEther();

public:
  EthernetController(Scheduler* scheduler, PriorityEncoder* wakeups, int hostAddress);

  void reset();

  void connectHostInterface(PacketEncapsulation* hostInterface);

  void connectTransceiver(EthernetTransceiver* transceiver);

  void hostPacketReceived(const EthernetPacket& packet);

  void pollInput(long long skew);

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

  void transmitWord();

  void startInput();

  void enableCountdownWakeup();

  MRTWakeupObserver* mrtWakeupObserver();

  void mrtWakeup();

  void etherRunning();

  void blockEther();

};


#endif
