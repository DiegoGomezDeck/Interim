package com.consultar.interim.cpu;

import com.consultar.interim.microcode.Task;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.words.Word16Field;

public class EmulatorFunctions implements TaskSpecificFunctions {

   private static final int              ACCUMULATOR_BITS  = 3;
   private static final int              IDISP_PAGE        = 0200;
   private static final int              ACSOURCE_PAGE     = 0;
   private static final short            SOFTWARE_BOOT     = (short) 0100000;
   private static final short            ETHERNET_COMMANDS = (short) 3;
   private static final int              MAX_SIO_BOARDS    = 4;
   private static final SpecialFunction2 F2_17             = SpecialFunction2.TASK_SPECIFIC_17;
   private static final Word16Field      BUS_0             = new Word16Field(15, 1);
   private static final Word16Field      BUS_5_TO_7        = new Word16Field(8, 3);
   private static final Word16Field      BUS_15            = new Word16Field(0, 1);

   private final SRegisterFunctions _sRegisters;
   private final Shifter            _shifter;
   private final DispatchMemory     _dispatch;
   private NoEthernetInterface      _noEthernet;
   private EthernetInterface        _ethernet;
   private boolean                  _softwareBootRequested;
   private SIOBoard[]               _sioBoards = new SIOBoard[4];
   private int                      _sioBoardCount;

   private boolean isEmulated(SpecialFunction2 f2) {
      return f2 == EmulatorFunctions.BUSODD || f2 == EmulatorFunctions.MAGIC || f2 == EmulatorFunctions.LOAD_DNS || f2 == EmulatorFunctions.ACDEST
            || f2 == EmulatorFunctions.LOAD_IR || f2 == EmulatorFunctions.IDISP || decodesACSOURCE(f2);
   }

   private boolean decodesACSOURCE(SpecialFunction2 f2) {
      return f2 == EmulatorFunctions.ACSOURCE || f2 == EmulatorFunctions.F2_17;
   }

   private int accumulator(final MicroInstruction instruction, int number) {
      return (instruction.rsel() & ~EmulatorFunctions.ACCUMULATOR_BITS) | (number ^ EmulatorFunctions.ACCUMULATOR_BITS);
   }

   private void doNovelShifts(final MicroInstruction instruction, Registers registers) {
      final boolean carryIn = NovaInstruction.carryOfFunction(NovaInstruction.carryOfCY(registers.ir(), registers.carry()), registers.aluc0());
      final short   result  = _shifter.rotate(instruction.f1(), registers.l(), carryIn);
      final boolean carry   = _shifter.rotatedCarry(instruction.f1(), registers.l(), carryIn);
      registers.loadSKIP(NovaInstruction.skips(registers.ir(), result, carry));
      if (!NovaInstruction.isNoLoad(registers.ir())) {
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
         return dispatch(ir, EmulatorFunctions.IDISP_PAGE);
      }
      if (decodesACSOURCE(f2)) {
         return dispatch(ir, EmulatorFunctions.ACSOURCE_PAGE);
      }
      return AddressModifier.NONE;
   }

   private int firstLevelDispatch(short bus) {
      return (EmulatorFunctions.BUS_0.isSetIn(bus) ? AddressModifier.NEXT_6 : AddressModifier.NONE) | EmulatorFunctions.BUS_5_TO_7.extractFrom(bus);
   }

   private int dispatch(short ir, int page) {
      if (NovaInstruction.isArithmetic(ir)) {
         return NovaInstruction.shComplement(ir);
      }
      return _dispatch.read(page + NovaInstruction.dispatchAddress(ir));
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

   private int rsel(final MicroInstruction instruction, final Registers registers) {
      if (decodesACSOURCE(instruction.f2())) {
         return accumulator(instruction, NovaInstruction.acs(registers.ir()));
      }
      if (instruction.f2() == EmulatorFunctions.ACDEST || instruction.f2() == EmulatorFunctions.LOAD_DNS) {
         return accumulator(instruction, NovaInstruction.acd(registers.ir()));
      }
      return instruction.rsel();
   }

   private short busAND(final MicroInstruction instruction) {
      return instruction.f1() == EmulatorFunctions.RSNF ? _ethernet.rsnf() : Bus.UNDRIVEN;
   }

   private boolean replacesLoadR(final MicroInstruction instruction) {
      return instruction.f2() == EmulatorFunctions.LOAD_DNS || instruction.f2() == EmulatorFunctions.MAGIC;
   }

   public static final SpecialFunction1 ESRB     = SpecialFunction1.TASK_SPECIFIC_15;
   public static final SpecialFunction1 RSNF     = SpecialFunction1.TASK_SPECIFIC_16;
   public static final SpecialFunction1 STARTF   = SpecialFunction1.TASK_SPECIFIC_17;
   public static final SpecialFunction2 BUSODD   = SpecialFunction2.TASK_SPECIFIC_10;
   public static final SpecialFunction2 MAGIC    = SpecialFunction2.TASK_SPECIFIC_11;
   public static final SpecialFunction2 LOAD_DNS = SpecialFunction2.TASK_SPECIFIC_12;
   public static final SpecialFunction2 ACDEST   = SpecialFunction2.TASK_SPECIFIC_13;
   public static final SpecialFunction2 LOAD_IR  = SpecialFunction2.TASK_SPECIFIC_14;
   public static final SpecialFunction2 IDISP    = SpecialFunction2.TASK_SPECIFIC_15;
   public static final SpecialFunction2 ACSOURCE = SpecialFunction2.TASK_SPECIFIC_16;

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
      return !instruction.hasTaskSpecificF2() || isEmulated(instruction.f2());
   }

   @Override
   public void answer(final MicroInstruction instruction, final Registers registers, TaskAnswers answers) {
      if (!isEmulated(instruction)) {
         answers.refuse();
         return;
      }
      answers.andOntoTheBUS(busAND(instruction));
      answers.selectR(rsel(instruction, registers));
      if (replacesLoadR(instruction)) {
         answers.replaceLoadR();
      }
   }

   @Override
   public short executeBS(final MicroInstruction instruction, Registers loadableRegisters) {
      throw new RuntimeException("the RAM board's S registers are the emulator's task-specific bus sources, as it is a RAM-related task");
   }

   @Override
   public int executeF1(SpecialFunction1 f1, short bus) {
      if (f1 == EmulatorFunctions.ESRB) {
         _sRegisters.selectBank(Task.EMULATOR, bus);
      }
      if (f1 == EmulatorFunctions.STARTF) {
         startf(bus);
      }
      return AddressModifier.NONE;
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
   public void block() {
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
      writer.writeBool("softwareBootRequested", _softwareBootRequested);
   }

   public final void restoreFrom(SnapshotReader reader) {
      _softwareBootRequested = reader.readBool("softwareBootRequested", _softwareBootRequested);
   }

   public void dispose() {
   }

}
