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
   private boolean                     _stopsSystemClock;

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
      _stopsSystemClock      = false;
   }

   public static boolean isRAMRelated(SpecialFunction1 f1) {
      return f1 == RAMRelatedFunctions.SWMODE || f1 == RAMRelatedFunctions.WRTRAM || f1 == RAMRelatedFunctions.RDRAM || f1 == RAMRelatedFunctions.RMR;
   }

   public final void executeF1(SpecialFunction1 f1, short bus) {
      _switchesMode     = f1 == RAMRelatedFunctions.SWMODE;
      _writesRAM        = f1 == RAMRelatedFunctions.WRTRAM;
      _readsRAM         = f1 == RAMRelatedFunctions.RDRAM;
      _stopsSystemClock = _readsRAM || _writesRAM;
      if (f1 == RAMRelatedFunctions.RMR) {
         _microInstructionBanks.loadResetModeRegister(bus);
      }
   }

   public final boolean takesSystemClockStop() {
      final boolean stops = _stopsSystemClock;
      _stopsSystemClock = false;
      return stops;
   }

   public final boolean accessesUndefinedBank() {
      return (_readsRAM || _writesRAM) && _controlRAM.selectsUndefinedBank();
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
      return Word16.fromInt(bus & 0xFFFF & (_controlRAM.readHalfword(_microInstructionBanks.rom0(), mpc) & 0xFFFF));
   }

   public final void completeWRTRAM(short m, short aluOutput) {
      if (_writesRAM) {
         _controlRAM.write(m, aluOutput);
         _writesRAM = false;
      }
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.writeBool(_switchesMode);
      writer.writeBool(_writesRAM);
      writer.writeBool(_readsRAM);
      writer.writeBool(_stopsSystemClock);
   }

   public final void restoreFrom(SnapshotReader reader) {
      _switchesMode     = reader.readBool();
      _writesRAM        = reader.readBool();
      _readsRAM         = reader.readBool();
      _stopsSystemClock = reader.readBool();
   }

   public void dispose() {
   }

}
