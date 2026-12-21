package com.consultar.interim.cpu;

import com.consultar.interim.microcode.Task;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.words.Word16Field;

public class EmulatorFunctions implements TaskSpecificFunctions {

   private static final int         ACCUMULATOR_BITS  = 3;
   private static final int         NONE              = 0;
   private static final int         NEXT_6            = 010;
   private static final int         IDISP_PAGE        = 0200;
   private static final int         SH_COMPLEMENT     = 3;
   private static final short       SOFTWARE_BOOT     = (short) 0100000;
   private static final short       ETHERNET_COMMANDS = (short) 3;
   private static final int         MAX_SIO_BOARDS    = 4;
   private static final Word16Field BUS_0             = new Word16Field(15, 1);
   private static final Word16Field BUS_5_TO_7        = new Word16Field(8, 3);
   private static final Word16Field BUS_15            = new Word16Field(0, 1);
   private static final Word16Field IR_0              = new Word16Field(15, 1);
   private static final Word16Field IR_1_TO_2         = new Word16Field(13, 2);
   private static final Word16Field IR_1_TO_7         = new Word16Field(8, 7);
   private static final Word16Field IR_3_TO_4         = new Word16Field(11, 2);
   private static final Word16Field IR_8_TO_9         = new Word16Field(6, 2);
   private static final Word16Field IR_12             = new Word16Field(3, 1);

   private final SRegisterFunctions _sRegisters;
   private final Shifter            _shifter;
   private final DispatchMemory     _dispatch;
   private NoEthernetInterface      _noEthernet;
   private EthernetInterface        _ethernet;
   private boolean                  _softwareBootRequested;
   private SIOBoard[]               _sioBoards = new SIOBoard[4];
   private int                      _sioBoardCount;

   private boolean isEmulated(SpecialFunction1 f1) {
      return f1 == EmulatorFunctions.ESRB || f1 == EmulatorFunctions.RSNF || f1 == EmulatorFunctions.STARTF || RAMRelatedFunctions.isRAMRelated(f1);
   }

   private boolean isEmulated(SpecialFunction2 f2) {
      return f2 == EmulatorFunctions.BUSODD || f2 == EmulatorFunctions.MAGIC || f2 == EmulatorFunctions.LOAD_DNS || f2 == EmulatorFunctions.ACDEST
            || f2 == EmulatorFunctions.LOAD_IR || f2 == EmulatorFunctions.IDISP || f2 == EmulatorFunctions.ACSOURCE;
   }

   private int accumulator(final MicroInstruction instruction, int irField) {
      return (instruction.rsel() & ~EmulatorFunctions.ACCUMULATOR_BITS) | (irField ^ EmulatorFunctions.ACCUMULATOR_BITS);
   }

   private void doNovelShifts(final MicroInstruction instruction, Registers registers) {
      final boolean carryIn = NovaInstruction.carryOfFunction(registers.ir(), NovaInstruction.carryOfCY(registers.ir(), registers.carry()),
                                                              registers.aluc0());
      final short   result  = _shifter.rotate(instruction.f1(), registers.l(), carryIn);
      final boolean carry   = _shifter.rotatedCarry(instruction.f1(), registers.l(), carryIn);
      registers.loadSKIP(NovaInstruction.skips(registers.ir(), result, carry));
      if (!EmulatorFunctions.IR_12.isSetIn(registers.ir())) {
         registers.loadR(rsel(instruction, registers), result);
         registers.loadCARRY(carry);
      }
   }

   private void doMagicShifts(final MicroInstruction instruction, Registers registers) {
      if (instruction.loadsR()) {
         registers.loadR(rsel(instruction, registers), _shifter.magic(instruction.f1(), registers.l(), registers.t()));
      }
   }

   private int modify(SpecialFunction2 f2, short bus, short ir) {
      if (f2 == EmulatorFunctions.BUSODD) {
         return EmulatorFunctions.BUS_15.extractFrom(bus);
      }
      if (f2 == EmulatorFunctions.LOAD_IR) {
         return firstLevelDispatch(bus);
      }
      if (f2 == EmulatorFunctions.IDISP) {
         return idisp(ir);
      }
      if (f2 == EmulatorFunctions.ACSOURCE) {
         return acsource(ir);
      }
      return EmulatorFunctions.NONE;
   }

   private int firstLevelDispatch(short bus) {
      return (EmulatorFunctions.BUS_0.isSetIn(bus) ? EmulatorFunctions.NEXT_6 : EmulatorFunctions.NONE)
            | EmulatorFunctions.BUS_5_TO_7.extractFrom(bus);
   }

   private int idisp(short ir) {
      if (EmulatorFunctions.IR_0.isSetIn(ir)) {
         return shComplement(ir);
      }
      return _dispatch.read(EmulatorFunctions.IDISP_PAGE + EmulatorFunctions.IR_1_TO_7.extractFrom(ir));
   }

   private int shComplement(short ir) {
      return EmulatorFunctions.SH_COMPLEMENT - EmulatorFunctions.IR_8_TO_9.extractFrom(ir);
   }

   private int acsource(short ir) {
      if (EmulatorFunctions.IR_0.isSetIn(ir)) {
         return shComplement(ir);
      }
      return _dispatch.read(EmulatorFunctions.IR_1_TO_7.extractFrom(ir));
   }

   private void startf(short bus) {
      if ((bus & 0xFFFF & (EmulatorFunctions.SOFTWARE_BOOT & 0xFFFF)) != 0) {
         _softwareBootRequested = true;
      }
      if ((bus & 0xFFFF & (EmulatorFunctions.ETHERNET_COMMANDS & 0xFFFF)) != 0) {
         _ethernet.startf(bus);
      }
      for (int board = 0; board < _sioBoardCount; board++) {
         _sioBoards[board].startf(bus);
      }
   }

   public static final SpecialFunction1 ESRB           = SpecialFunction1.TASK_SPECIFIC_15;
   public static final SpecialFunction1 RSNF           = SpecialFunction1.TASK_SPECIFIC_16;
   public static final SpecialFunction1 STARTF         = SpecialFunction1.TASK_SPECIFIC_17;
   public static final BusSource        READ_SLOCATION = BusSource.TASK_SPECIFIC_3;
   public static final BusSource        LOAD_SLOCATION = BusSource.TASK_SPECIFIC_4;
   public static final SpecialFunction2 BUSODD         = SpecialFunction2.TASK_SPECIFIC_10;
   public static final SpecialFunction2 MAGIC          = SpecialFunction2.TASK_SPECIFIC_11;
   public static final SpecialFunction2 LOAD_DNS       = SpecialFunction2.TASK_SPECIFIC_12;
   public static final SpecialFunction2 ACDEST         = SpecialFunction2.TASK_SPECIFIC_13;
   public static final SpecialFunction2 LOAD_IR        = SpecialFunction2.TASK_SPECIFIC_14;
   public static final SpecialFunction2 IDISP          = SpecialFunction2.TASK_SPECIFIC_15;
   public static final SpecialFunction2 ACSOURCE       = SpecialFunction2.TASK_SPECIFIC_16;

   public EmulatorFunctions(SRegisterFunctions sRegisters, DispatchMemory dispatch) {
      _sRegisters            = sRegisters;
      _shifter               = new Shifter();
      _dispatch              = dispatch;
      _noEthernet            = new NoEthernetInterface();
      _ethernet              = _noEthernet;
      _softwareBootRequested = false;
      _sioBoardCount         = 0;
   }

   public final void connectEthernet(EthernetInterface ethernet) {
      _ethernet = ethernet;
   }

   public final void connectSIOBoard(SIOBoard board) {
      if (_sioBoardCount == EmulatorFunctions.MAX_SIO_BOARDS) {
         throw new RuntimeException("no slot left for another SIO board");
      }
      _sioBoards[_sioBoardCount] = board;
      _sioBoardCount++;
   }

   @Override
   public boolean isEmulated(final MicroInstruction instruction) {
      return (!instruction.hasTaskSpecificF1() || isEmulated(instruction.f1())) && instruction.f1() != SpecialFunction1.BLOCK
            && (!instruction.hasTaskSpecificF2() || isEmulated(instruction.f2()));
   }

   @Override
   public int rsel(final MicroInstruction instruction, final Registers registers) {
      if (instruction.f2() == EmulatorFunctions.ACSOURCE) {
         return accumulator(instruction, EmulatorFunctions.IR_1_TO_2.extractFrom(registers.ir()));
      }
      if (instruction.f2() == EmulatorFunctions.ACDEST || instruction.f2() == EmulatorFunctions.LOAD_DNS) {
         return accumulator(instruction, EmulatorFunctions.IR_3_TO_4.extractFrom(registers.ir()));
      }
      return instruction.rsel();
   }

   @Override
   public short executeBS(final MicroInstruction instruction, Registers loadableRegisters) {
      throw new RuntimeException("the RAM board's S registers are the emulator's task-specific bus sources, as it is a RAM-related task");
   }

   @Override
   public short busAND(final MicroInstruction instruction) {
      return instruction.f1() == EmulatorFunctions.RSNF ? _ethernet.rsnf() : Bus.UNDRIVEN;
   }

   @Override
   public void executeF1(SpecialFunction1 f1, short bus) {
      if (f1 == EmulatorFunctions.ESRB) {
         _sRegisters.selectBank(Task.EMULATOR, bus);
      }
      if (f1 == EmulatorFunctions.STARTF) {
         startf(bus);
      }
   }

   @Override
   public int executeF2(final MicroInstruction instruction, short bus, Registers loadableRegisters) {
      final int modifier = modify(instruction.f2(), bus, loadableRegisters.ir());
      if (instruction.f2() == EmulatorFunctions.LOAD_IR) {
         loadableRegisters.loadIR(bus);
         loadableRegisters.loadSKIP(false);
      }
      if (instruction.f2() == EmulatorFunctions.LOAD_DNS) {
         doNovelShifts(instruction, loadableRegisters);
      }
      if (instruction.f2() == EmulatorFunctions.MAGIC) {
         doMagicShifts(instruction, loadableRegisters);
      }
      return modifier;
   }

   @Override
   public boolean replacesLoadR(final MicroInstruction instruction) {
      return instruction.f2() == EmulatorFunctions.LOAD_DNS || instruction.f2() == EmulatorFunctions.MAGIC;
   }

   @Override
   public void block() {
      throw new RuntimeException("the emulator task cannot be blocked");
   }

   @Override
   public void switchedTo() {
   }

   @Override
   public void executing() {
   }

   public final boolean isSoftwareBootRequested() {
      return _softwareBootRequested;
   }

   public final void clearSoftwareBootRequest() {
      _softwareBootRequested = false;
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.writeBool(_softwareBootRequested);
   }

   public final void restoreFrom(SnapshotReader reader) {
      _softwareBootRequested = reader.readBool();
   }

   public void dispose() {
   }

}
