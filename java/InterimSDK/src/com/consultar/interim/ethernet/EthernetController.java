package com.consultar.interim.ethernet;

import com.consultar.interim.cpu.EthernetInterface;
import com.consultar.interim.cpu.PriorityEncoder;
import com.consultar.interim.display.MRTWakeupObserver;
import com.consultar.interim.microcode.Task;
import com.consultar.interim.timing.Scheduler;
import com.consultar.interim.words.Word16;

public class EthernetController implements EthernetInterface {

   private static final int   UNDRIVEN_BUS_0_TO_7      = 0177400;
   private static final int   IOCMD_BITS               = 3;
   private static final int   FIFO_WORDS               = 16;
   private static final int   FIFO_FULL_FOR_OUTPUT     = 15;
   private static final int   FIFO_WAKEUP_WORDS        = 2;
   private static final long  TRANSMISSION_NANOSECONDS = 87075;
   private static final long  INPUT_POLL_NANOSECONDS   = 5400;
   private static final short UNCOMPUTED_CHECKSUM      = (short) 0177777;
   private static final short STATUS_ALWAYS_SET        = (short) 0177700;
   private static final short NO_DATA_LATE             = (short) 040;
   private static final short NO_COLLISION             = (short) 020;
   private static final short NO_BAD_CRC               = (short) 010;
   private static final short IOCMD_STATUS             = (short) 06;
   private static final short COMPLETE                 = (short) 01;

   private final Scheduler          _scheduler;
   private final PriorityEncoder    _wakeups;
   private final int                _hostAddress;
   private EthernetFIFOTransmission _transmission;
   private NoPacketEncapsulation    _noHostInterface;
   private PacketEncapsulation      _hostInterface;
   private EthernetPacket           _outgoingPacket;
   private EthernetPacketArrival    _packetArrival;
   private EthernetInputPoll        _inputPoll;
   private EthernetCountdownWakeup  _countdownWakeupObserver;
   private EthernetInputState       _inputState;
   private EthernetPacket           _incomingPacket;
   private int                      _incomingWord;
   private boolean                  _inputPollActive;
   private boolean                  _inGone;
   private boolean                  _outGone;
   private int                      _iocmd;
   private short                    _status;
   private boolean                  _outputBusy;
   private boolean                  _inputBusy;
   private boolean                  _countdownWakeup;
   private boolean                  _endOfTransmission;
   private short[]                  _fifo = new short[16];
   private int                      _fifoFirst;
   private int                      _fifoCount;

   private void transmitFIFO(boolean end) {
      _endOfTransmission = end;
      _scheduler.reschedule(_transmission, EthernetController.TRANSMISSION_NANOSECONDS);
   }

   private void appendFIFOToOutgoingPacket() {
      for (int word = 0; word < _fifoCount; word++) {
         _outgoingPacket.append(_fifo[(_fifoFirst + word) % EthernetController.FIFO_WORDS]);
      }
   }

   private void sendOutgoingPacket() {
      _hostInterface.send(_outgoingPacket);
      _outgoingPacket.clear();
   }

   private void receiveWord() {
      if (_fifoCount >= EthernetController.FIFO_WORDS) {
         return;
      }
      pushFIFO(nextIncomingWord());
      if (isIncomingPacketDone()) {
         endInput();
      }
      if (_fifoCount >= EthernetController.FIFO_WAKEUP_WORDS) {
         wakeEther();
      }
   }

   private short nextIncomingWord() {
      final int index = _incomingWord;
      _incomingWord++;
      return index < _incomingPacket.length() ? _incomingPacket.word(index) : EthernetController.UNCOMPUTED_CHECKSUM;
   }

   private boolean isIncomingPacketDone() {
      return _incomingWord > _incomingPacket.length();
   }

   private void endInput() {
      _inGone          = true;
      _inputState      = EthernetInputState.RECEIVER_DONE;
      _inputPollActive = false;
      _incomingPacket.clear();
      wakeEther();
   }

   private void pushFIFO(short word) {
      _fifo[(_fifoFirst + _fifoCount) % EthernetController.FIFO_WORDS] = word;
      _fifoCount++;
   }

   private void clearFIFO() {
      _fifoFirst = 0;
      _fifoCount = 0;
   }

   private void wakeEther() {
      _wakeups.assertWakeup(Task.ETHER);
   }

   public EthernetController(Scheduler scheduler, PriorityEncoder wakeups, int hostAddress) {
      _scheduler               = scheduler;
      _wakeups                 = wakeups;
      _hostAddress             = hostAddress;
      _transmission            = new EthernetFIFOTransmission();
      _noHostInterface         = new NoPacketEncapsulation();
      _hostInterface           = _noHostInterface;
      _outgoingPacket          = new EthernetPacket();
      _packetArrival           = new EthernetPacketArrival();
      _inputPoll               = new EthernetInputPoll();
      _countdownWakeupObserver = new EthernetCountdownWakeup();
      _inputState              = EthernetInputState.RECEIVER_OFF;
      _incomingPacket          = new EthernetPacket();
      _incomingWord            = 0;
      _inputPollActive         = false;
      _inGone                  = false;
      _outGone                 = false;
      _iocmd                   = 0;
      _status                  = (short) 0;
      _outputBusy              = false;
      _inputBusy               = false;
      _countdownWakeup         = false;
      _endOfTransmission       = false;
      _fifoFirst               = 0;
      _fifoCount               = 0;
      for (int word = 0; word < EthernetController.FIFO_WORDS; word++) {
         _fifo[word] = (short) 0;
      }
   }

   public final void reset() {
      _transmission.connect(this);
      _inputPoll.connect(this);
      _packetArrival.connect(this);
      _countdownWakeupObserver.connect(this);
      _inputPollActive = false;
      _countdownWakeup = false;
      resetInterface();
   }

   public final void connectHostInterface(PacketEncapsulation hostInterface) {
      _hostInterface = hostInterface;
      _hostInterface.registerReceiver(_packetArrival);
   }

   public final void hostPacketReceived(final EthernetPacket packet) {
      if (_inputState == EthernetInputState.RECEIVER_WAITING) {
         _incomingPacket.copyFrom(packet);
         _incomingWord = 0;
         _inputState   = EthernetInputState.RECEIVING;
      }
   }

   public final void pollInput(long skew) {
      if (_inputState == EthernetInputState.RECEIVING) {
         receiveWord();
      }
      else if (_inputState != EthernetInputState.RECEIVER_WAITING) {
         _inputPollActive = false;
      }
      if (_inputPollActive) {
         _scheduler.schedule(_inputPoll, EthernetController.INPUT_POLL_NANOSECONDS - skew);
      }
   }

   @Override
   public short rsnf() {
      return Word16.fromInt(EthernetController.UNDRIVEN_BUS_0_TO_7 | _hostAddress);
   }

   @Override
   public void startf(short bus) {
      _iocmd = bus & 0xFFFF & EthernetController.IOCMD_BITS;
      wakeEther();
   }

   public final int iocmd() {
      return _iocmd;
   }

   public final short status() {
      return _status;
   }

   public final boolean dataLate() {
      return false;
   }

   public final boolean collision() {
      return false;
   }

   public final boolean operationDone() {
      return _outGone || (_inGone && !_inputBusy);
   }

   public final boolean fifoEmpty() {
      return _fifoCount == 0;
   }

   public final void resetInterface() {
      _status     = Word16.fromInt(EthernetController.STATUS_ALWAYS_SET & 0xFFFF | EthernetController.NO_DATA_LATE & 0xFFFF
            | EthernetController.NO_COLLISION & 0xFFFF | EthernetController.NO_BAD_CRC & 0xFFFF | EthernetController.IOCMD_STATUS & 0xFFFF
            | EthernetController.COMPLETE & 0xFFFF);
      _iocmd      = 0;
      _outputBusy = false;
      _inputBusy  = false;
      _inGone     = false;
      _outGone    = false;
      _inputState = EthernetInputState.RECEIVER_OFF;
      _outgoingPacket.clear();
      _incomingPacket.clear();
      clearFIFO();
      blockEther();
   }

   public final short lookInputFIFO() {
      return (short) (fifoEmpty() ? 0 : _fifo[_fifoFirst] & 0xFFFF);
   }

   public final short readInputFIFO() {
      if (fifoEmpty()) {
         return (short) 0;
      }
      final short word = _fifo[_fifoFirst];
      _fifoFirst = (_fifoFirst + 1) % EthernetController.FIFO_WORDS;
      _fifoCount--;
      if (_fifoCount < EthernetController.FIFO_WAKEUP_WORDS) {
         if (_inGone) {
            _inputBusy = false;
            wakeEther();
         }
         else {
            blockEther();
         }
      }
      return word;
   }

   public final void writeOutputFIFO(short word) {
      if (_fifoCount == EthernetController.FIFO_WORDS) {
         _fifoFirst = (_fifoFirst + 1) % EthernetController.FIFO_WORDS;
         _fifoCount--;
      }
      pushFIFO(word);
      if (_fifoCount == EthernetController.FIFO_FULL_FOR_OUTPUT) {
         if (_outputBusy) {
            transmitFIFO(false);
         }
         blockEther();
      }
   }

   public final void startOutput() {
      _outputBusy = true;
      wakeEther();
   }

   public final void endTransmission() {
      transmitFIFO(true);
      blockEther();
   }

   public final void fifoTransmitted() {
      if (!_outputBusy) {
         return;
      }
      appendFIFOToOutgoingPacket();
      clearFIFO();
      if (_endOfTransmission) {
         _outputBusy = false;
         _outGone    = true;
         sendOutgoingPacket();
      }
      wakeEther();
   }

   public final void startInput() {
      _incomingPacket.clear();
      _inputState = EthernetInputState.RECEIVER_WAITING;
      _inputBusy  = true;
      blockEther();
      if (!_inputPollActive) {
         _scheduler.schedule(_inputPoll, EthernetController.INPUT_POLL_NANOSECONDS);
         _inputPollActive = true;
      }
   }

   public final void enableCountdownWakeup() {
      _countdownWakeup = true;
   }

   public final MRTWakeupObserver mrtWakeupObserver() {
      return _countdownWakeupObserver;
   }

   public final void mrtWakeup() {
      if (_countdownWakeup) {
         wakeEther();
      }
   }

   public final void etherRunning() {
      if (_countdownWakeup) {
         _countdownWakeup = false;
         blockEther();
      }
   }

   public final void blockEther() {
      _wakeups.removeWakeup(Task.ETHER);
   }

   public void dispose() {
   }

}
