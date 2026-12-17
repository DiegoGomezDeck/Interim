package com.consultar.altoalan.ethernet;

import com.consultar.altoalan.cpu.EthernetInterface;
import com.consultar.altoalan.cpu.PriorityEncoder;
import com.consultar.altoalan.cpu.Task;
import com.consultar.altoalan.timing.Scheduler;
import com.consultar.altoalan.words.Word16;

public class EthernetController implements EthernetInterface {

   private static final int   UNDRIVEN_BUS_0_TO_7      = 0177400;
   private static final int   IOCMD_BITS               = 3;
   private static final int   FIFO_WORDS               = 16;
   private static final int   FIFO_FULL_FOR_OUTPUT     = 15;
   private static final int   FIFO_WAKEUP_WORDS        = 2;
   private static final long  TRANSMISSION_NANOSECONDS = 87075;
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
      _scheduler.schedule(_transmission, EthernetController.TRANSMISSION_NANOSECONDS);
   }

   private void clearFIFO() {
      _fifoFirst = 0;
      _fifoCount = 0;
   }

   private void wakeEther() {
      _wakeups.assertWakeup(Task.ETHER);
   }

   public EthernetController(Scheduler scheduler, PriorityEncoder wakeups, int hostAddress) {
      _scheduler         = scheduler;
      _wakeups           = wakeups;
      _hostAddress       = hostAddress;
      _transmission      = new EthernetFIFOTransmission();
      _iocmd             = 0;
      _status            = (short) 0;
      _outputBusy        = false;
      _inputBusy         = false;
      _countdownWakeup   = false;
      _endOfTransmission = false;
      _fifoFirst         = 0;
      _fifoCount         = 0;
      for (int word = 0; word < EthernetController.FIFO_WORDS; word++) {
         _fifo[word] = (short) 0;
      }
   }

   public final void reset() {
      _transmission.connect(this);
      _countdownWakeup = false;
      resetInterface();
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
      return !_outputBusy && !_inputBusy;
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
         blockEther();
      }
      return word;
   }

   public final void writeOutputFIFO(short word) {
      if (_fifoCount == EthernetController.FIFO_WORDS) {
         _fifoFirst = (_fifoFirst + 1) % EthernetController.FIFO_WORDS;
         _fifoCount--;
      }
      _fifo[(_fifoFirst + _fifoCount) % EthernetController.FIFO_WORDS] = word;
      _fifoCount++;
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
      clearFIFO();
      if (_endOfTransmission) {
         _outputBusy = false;
      }
      wakeEther();
   }

   public final void startInput() {
      _inputBusy = true;
      blockEther();
   }

   public final void enableCountdownWakeup() {
      _countdownWakeup = true;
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
