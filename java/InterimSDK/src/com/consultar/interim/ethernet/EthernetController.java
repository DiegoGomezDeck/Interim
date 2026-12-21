package com.consultar.interim.ethernet;

import com.consultar.interim.cpu.EthernetInterface;
import com.consultar.interim.cpu.PriorityEncoder;
import com.consultar.interim.display.MRTWakeupObserver;
import com.consultar.interim.microcode.Task;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.timing.AltoTiming;
import com.consultar.interim.timing.ScheduledEvents;
import com.consultar.interim.timing.Scheduler;
import com.consultar.interim.words.Word16;
import com.consultar.interim.words.WordFIFO;

public class EthernetController implements EthernetInterface {

   private static final int   UNDRIVEN_BUS_0_TO_7  = 0177400;
   private static final int   IOCMD_BITS           = 3;
   private static final int   FIFO_FULL_FOR_OUTPUT = 15;
   private static final int   FIFO_FULL_FOR_INPUT  = 15;
   private static final int   FIFO_WAKEUP_WORDS    = 2;
   private static final short STATUS_ALWAYS_SET    = (short) 0177700;
   private static final short NO_DATA_LATE         = (short) 040;
   private static final short NO_COLLISION         = (short) 020;
   private static final short NO_BAD_CRC           = (short) 010;
   private static final short IOCMD_STATUS         = (short) 06;
   private static final int   IOCMD_STATUS_SHIFT   = 1;
   private static final short COMPLETE             = (short) 01;

   private final Scheduler            _scheduler;
   private final PriorityEncoder      _wakeups;
   private int                        _hostAddress;
   private EthernetWordTransmission   _transmission;
   private EthernetCarrierSense       _carrierSense;
   private PacketTransceiver          _packetTransceiver;
   private EthernetTransceiver        _transceiver;
   private EthernetTransceiverSignals _transceiverSignals;
   private EthernetCountdownWakeup    _countdownWakeupObserver;
   private EthernetInputState         _inputState;
   private boolean                    _inGone;
   private boolean                    _outGone;
   private int                        _iocmd;
   private boolean                    _outputBusy;
   private boolean                    _inputBusy;
   private boolean                    _countdownWakeup;
   private boolean                    _endOfTransmission;
   private boolean                    _deferring;
   private boolean                    _transmitting;
   private boolean                    _checksumTransmitted;
   private boolean                    _collision;
   private boolean                    _dataLate;
   private boolean                    _writeLatchFull;
   private short                      _writeLatch;
   private WordFIFO                   _fifo;

   private boolean isBusy() {
      return _inputState != EthernetInputState.RECEIVER_OFF || _outputBusy;
   }

   private boolean inputDataReady() {
      return _inputBusy && _fifo.count() >= EthernetController.FIFO_WAKEUP_WORDS;
   }

   private void startTransmitting() {
      if (!isReadyToTransmit()) {
         return;
      }
      if (_transceiver.carrier()) {
         _deferring = true;
         _scheduler.reschedule(_carrierSense, AltoTiming.CYCLE_NANOSECONDS);
         return;
      }
      _deferring           = false;
      _transmitting        = true;
      _checksumTransmitted = false;
      transmitWord();
   }

   private boolean isReadyToTransmit() {
      return _outputBusy && !_transmitting && (isFIFOFullForOutput() || _endOfTransmission);
   }

   private boolean isFIFOFullForOutput() {
      return _fifo.count() >= EthernetController.FIFO_FULL_FOR_OUTPUT;
   }

   private void endOutput() {
      _transmitting = false;
      _outputBusy   = false;
      _outGone      = true;
      _transceiver.endTransmission();
      wakeEther();
   }

   private void latchIncomingWord(short word) {
      if (_writeLatchFull) {
         _dataLate = true;
         wakeEther();
      }
      else {
         _writeLatch     = word;
         _writeLatchFull = true;
      }
   }

   private void writeLatchToFIFO() {
      if (_writeLatchFull && _fifo.count() < EthernetController.FIFO_FULL_FOR_INPUT) {
         _fifo.load(_writeLatch);
         _writeLatchFull = false;
      }
   }

   private void endInput() {
      _inGone     = true;
      _inputState = EthernetInputState.RECEIVER_DONE;
      if (_fifo.count() < EthernetController.FIFO_WAKEUP_WORDS) {
         goInputGone();
      }
      else {
         wakeEther();
      }
   }

   private void goInputGone() {
      _inputBusy = false;
      wakeEther();
   }

   private void wakeEther() {
      _wakeups.assertWakeup(Task.ETHER);
   }

   public EthernetController(Scheduler scheduler, PriorityEncoder wakeups, int hostAddress) {
      _scheduler               = scheduler;
      _wakeups                 = wakeups;
      _hostAddress             = hostAddress;
      _transmission            = new EthernetWordTransmission();
      _carrierSense            = new EthernetCarrierSense();
      _packetTransceiver       = new PacketTransceiver(scheduler);
      _transceiver             = _packetTransceiver;
      _transceiverSignals      = new EthernetTransceiverSignals();
      _countdownWakeupObserver = new EthernetCountdownWakeup();
      _inputState              = EthernetInputState.RECEIVER_OFF;
      _inGone                  = false;
      _outGone                 = false;
      _iocmd                   = 0;
      _outputBusy              = false;
      _inputBusy               = false;
      _countdownWakeup         = false;
      _endOfTransmission       = false;
      _deferring               = false;
      _transmitting            = false;
      _checksumTransmitted     = false;
      _collision               = false;
      _dataLate                = false;
      _writeLatchFull          = false;
      _writeLatch              = (short) 0;
      _fifo                    = new WordFIFO();
   }

   public final void reset() {
      _transmission.connect(this);
      _carrierSense.connect(this);
      _transceiverSignals.connect(this);
      _countdownWakeupObserver.connect(this);
      _packetTransceiver.attach(_transceiverSignals);
      _countdownWakeup = false;
      resetInterface();
   }

   public final void connectHostInterface(PacketEncapsulation hostInterface) {
      _packetTransceiver.connect(hostInterface);
      _transceiver = _packetTransceiver;
   }

   public final void connectTransceiver(EthernetTransceiver transceiver) {
      _transceiver = transceiver;
      _transceiver.attach(_transceiverSignals);
   }

   public final void addEventsTo(ScheduledEvents events) {
      events.add(_transmission);
      events.add(_carrierSense);
      _packetTransceiver.addEventsTo(events);
   }

   public final void carrierStarted() {
      if (_inputState == EthernetInputState.RECEIVER_WAITING) {
         _inputState = EthernetInputState.RECEIVING;
      }
   }

   public final void wordReceived(short word) {
      if (_inputState == EthernetInputState.RECEIVING) {
         latchIncomingWord(word);
         writeLatchToFIFO();
         if (_fifo.count() >= EthernetController.FIFO_WAKEUP_WORDS) {
            wakeEther();
         }
      }
   }

   public final void carrierEnded() {
      if (_inputState == EthernetInputState.RECEIVING) {
         endInput();
      }
   }

   public final void collisionDetected() {
      _collision = true;
      wakeEther();
   }

   @Override
   public short rsnf() {
      return Word16.fromInt(EthernetController.UNDRIVEN_BUS_0_TO_7 | _hostAddress);
   }

   @Override
   public void startf(short bus) {
      final int command = bus & 0xFFFF & EthernetController.IOCMD_BITS;
      if (command != 0) {
         _iocmd |= command;
         wakeEther();
      }
   }

   public final int iocmd() {
      return _iocmd;
   }

   public final short status() {
      final int commandsIssued = EthernetController.IOCMD_STATUS & 0xFFFF & ~(_iocmd << EthernetController.IOCMD_STATUS_SHIFT);
      final int noDataLate     = _dataLate ? 0 : EthernetController.NO_DATA_LATE & 0xFFFF;
      final int noCollision    = _collision ? 0 : EthernetController.NO_COLLISION & 0xFFFF;
      return Word16.fromInt(EthernetController.STATUS_ALWAYS_SET & 0xFFFF | noDataLate | noCollision | EthernetController.NO_BAD_CRC & 0xFFFF
            | commandsIssued | EthernetController.COMPLETE & 0xFFFF);
   }

   public final boolean dataLate() {
      return _dataLate;
   }

   public final boolean collision() {
      return _collision;
   }

   public final boolean operationDone() {
      return _outGone || (_inGone && !_inputBusy);
   }

   public final boolean post() {
      return dataLate() || _iocmd != 0 || operationDone();
   }

   public final boolean fifoEmpty() {
      return _fifo.isEmpty();
   }

   public final void resetInterface() {
      if (_transmitting) {
         _transmitting = false;
         _transceiver.abortTransmission();
      }
      _iocmd             = 0;
      _outputBusy        = false;
      _inputBusy         = false;
      _inGone            = false;
      _outGone           = false;
      _endOfTransmission = false;
      _deferring         = false;
      _collision         = false;
      _dataLate          = false;
      _writeLatchFull    = false;
      _inputState        = EthernetInputState.RECEIVER_OFF;
      _fifo.clear();
      blockEther();
   }

   public final short lookInputFIFO() {
      return _fifo.first();
   }

   public final short readInputFIFO() {
      if (fifoEmpty() && !isBusy()) {
         return _fifo.first();
      }
      final short word = _fifo.take();
      writeLatchToFIFO();
      if (_fifo.count() < EthernetController.FIFO_WAKEUP_WORDS) {
         if (_inGone) {
            goInputGone();
         }
         else {
            blockEther();
         }
      }
      return word;
   }

   public final void writeOutputFIFO(short word) {
      _fifo.load(word);
      if (isFIFOFullForOutput()) {
         blockEther();
         startTransmitting();
      }
   }

   public final void startOutput() {
      _outputBusy = true;
      wakeEther();
   }

   public final void endTransmission() {
      _endOfTransmission = true;
      blockEther();
      startTransmitting();
   }

   public final void senseCarrier() {
      if (_deferring) {
         _deferring = false;
         startTransmitting();
      }
   }

   public final void transmitWord() {
      if (!_transmitting) {
         return;
      }
      if (!_fifo.isEmpty()) {
         _transceiver.transmit(_fifo.take());
         if (!_endOfTransmission && !isFIFOFullForOutput()) {
            wakeEther();
         }
      }
      else if (!_checksumTransmitted) {
         _transceiver.transmit(EthernetPacket.UNCOMPUTED_CHECKSUM);
         _checksumTransmitted = true;
      }
      else {
         endOutput();
         return;
      }
      _scheduler.reschedule(_transmission, EthernetTiming.WORD_NANOSECONDS);
   }

   public final void startInput() {
      _inputState = EthernetInputState.RECEIVER_WAITING;
      _inputBusy  = true;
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
         if (!post() && !inputDataReady()) {
            blockEther();
         }
      }
   }

   public final void blockEther() {
      _wakeups.removeWakeup(Task.ETHER);
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.writeInt(_hostAddress);
      _packetTransceiver.saveTo(writer);
      writer.writeInt(_inputState.getValue());
      writer.writeBool(_inGone);
      writer.writeBool(_outGone);
      writer.writeInt(_iocmd);
      writer.writeBool(_outputBusy);
      writer.writeBool(_inputBusy);
      writer.writeBool(_countdownWakeup);
      writer.writeBool(_endOfTransmission);
      writer.writeBool(_deferring);
      writer.writeBool(_transmitting);
      writer.writeBool(_checksumTransmitted);
      writer.writeBool(_collision);
      writer.writeBool(_dataLate);
      writer.writeBool(_writeLatchFull);
      writer.writeWord(_writeLatch);
      writer.writeFIFO(_fifo);
   }

   public final void restoreFrom(SnapshotReader reader) {
      _hostAddress = reader.readInt();
      _packetTransceiver.restoreFrom(reader);
      _inputState          = EthernetInputState.forValue(reader.readInt());
      _inGone              = reader.readBool();
      _outGone             = reader.readBool();
      _iocmd               = reader.readInt();
      _outputBusy          = reader.readBool();
      _inputBusy           = reader.readBool();
      _countdownWakeup     = reader.readBool();
      _endOfTransmission   = reader.readBool();
      _deferring           = reader.readBool();
      _transmitting        = reader.readBool();
      _checksumTransmitted = reader.readBool();
      _collision           = reader.readBool();
      _dataLate            = reader.readBool();
      _writeLatchFull      = reader.readBool();
      _writeLatch          = reader.readWord();
      reader.readFIFO(_fifo);
   }

   public void dispose() {
   }

}
