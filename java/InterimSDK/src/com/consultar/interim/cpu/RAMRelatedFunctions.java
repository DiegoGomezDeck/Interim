package com.consultar.interim.cpu;

import com.consultar.interim.microcode.Task;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.words.Word16;

public class RAMRelatedFunctions {

   private final ControlRAM            _controlRAM;
   private final MicroInstructionBanks _microInstructionBanks;
   private boolean                     _switchesMode;
   private boolean                     _writesRAM;
   private boolean                     _readsRAM;
   private SystemClockStop             _systemClockStop;

   private void stopSystemClock() {
      _systemClockStop = _systemClockStop == SystemClockStop.SPENT_IN_MEMORY_WAIT ? SystemClockStop.NONE : SystemClockStop.PENDING;
   }

   public static final SpecialFunction1 SWMODE = SpecialFunction1.TASK_SPECIFIC_10;
   public static final SpecialFunction1 WRTRAM = SpecialFunction1.TASK_SPECIFIC_11;
   public static final SpecialFunction1 RDRAM  = SpecialFunction1.TASK_SPECIFIC_12;
   public static final SpecialFunction1 RMR    = SpecialFunction1.TASK_SPECIFIC_13;

   public RAMRelatedFunctions(ControlRAM controlRAM, MicroInstructionBanks microInstructionBanks) {
      _controlRAM            = controlRAM;
      _microInstructionBanks = microInstructionBanks;
      _switchesMode          = false;
      _writesRAM             = false;
      _readsRAM              = false;
      _systemClockStop       = SystemClockStop.NONE;
   }

   public static boolean isRAMRelated(SpecialFunction1 f1) {
      return f1 == RAMRelatedFunctions.SWMODE || f1 == RAMRelatedFunctions.WRTRAM || f1 == RAMRelatedFunctions.RDRAM || f1 == RAMRelatedFunctions.RMR;
   }

   public final void executeF1(SpecialFunction1 f1, short aluOutput) {
      _switchesMode = f1 == RAMRelatedFunctions.SWMODE;
      _writesRAM    = f1 == RAMRelatedFunctions.WRTRAM;
      _readsRAM     = f1 == RAMRelatedFunctions.RDRAM;
      if (f1 == RAMRelatedFunctions.RMR) {
         _microInstructionBanks.loadResetModeRegister(aluOutput);
      }
   }

   public final boolean stopsNextCycle() {
      return _systemClockStop == SystemClockStop.PENDING;
   }

   public final void consumeNextCycleStop() {
      _systemClockStop = SystemClockStop.NONE;
   }

   public final boolean spendsSystemClockStopInMemoryWait() {
      if (!(_readsRAM || _writesRAM) || _systemClockStop == SystemClockStop.SPENT_IN_MEMORY_WAIT) {
         return false;
      }
      _systemClockStop = SystemClockStop.SPENT_IN_MEMORY_WAIT;
      return true;
   }

   public final void completeSWMODE(Task task, int next) {
      if (_switchesMode) {
         _microInstructionBanks.switchMode(task, next);
         _switchesMode = false;
      }
   }

   public final short completeRDRAM(short bus, int mpc) {
      if (!_readsRAM) {
         return bus;
      }
      _readsRAM = false;
      stopSystemClock();
      return Word16.fromInt(bus & 0xFFFF & (_controlRAM.readHalfword(_microInstructionBanks.rom0(), mpc) & 0xFFFF));
   }

   public final void completeWRTRAM(short m, short aluOutput) {
      if (_writesRAM) {
         _controlRAM.write(m, aluOutput);
         _writesRAM = false;
         stopSystemClock();
      }
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.writeBool("switchesMode", _switchesMode);
      writer.writeBool("writesRAM", _writesRAM);
      writer.writeBool("readsRAM", _readsRAM);
      writer.writeInt("systemClockStop", _systemClockStop.getValue());
   }

   public final void restoreFrom(SnapshotReader reader) {
      _switchesMode    = reader.readBool("switchesMode", _switchesMode);
      _writesRAM       = reader.readBool("writesRAM", _writesRAM);
      _readsRAM        = reader.readBool("readsRAM", _readsRAM);
      _systemClockStop = SystemClockStop.forValue(reader.readInt("systemClockStop", _systemClockStop.getValue()));
   }

   public void dispose() {
   }

}
