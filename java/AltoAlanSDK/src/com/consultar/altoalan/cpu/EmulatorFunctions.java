package com.consultar.altoalan.cpu;

import com.consultar.altoalan.words.Word16;
import com.consultar.altoalan.words.Word16Field;

public class EmulatorFunctions implements TaskSpecificFunctions {

   private static final int         BUS_0_TO_7        = 0177400;
   private static final int         ACCUMULATOR_BITS  = 3;
   private static final int         NONE              = 0;
   private static final int         NEXT_6            = 010;
   private static final int         SH_COMPLEMENT     = 3;
   private static final int         JUMP_GROUP        = 0;
   private static final int         LDA               = 1;
   private static final int         STA               = 2;
   private static final int         LDA_DISPATCH      = 4;
   private static final int         STA_DISPATCH      = 5;
   private static final int         CONVERT_IR_4_TO_7 = 6;
   private static final int         CONVERT_DISPATCH  = 016;
   private static final int         CONVERT_IR_3_TO_7 = 016;
   private static final int         AUGMENTED         = 3;
   private static final int         CYCLE             = 0;
   private static final int         NOPAR             = 2;
   private static final int         JSRII             = 011;
   private static final int         JSRIS             = 012;
   private static final int         SWAT              = 037;
   private static final int         SWAT_DISPATCH     = 017;
   private static final int         TRAP_DISPATCH     = 016;
   private static final int         COM               = 0;
   private static final int         MOV               = 2;
   private static final int         AND               = 7;
   private static final int         CY_Z              = 1;
   private static final int         CY_O              = 2;
   private static final int         CY_C              = 3;
   private static final int         SKP               = 1;
   private static final int         SZC               = 2;
   private static final int         SNC               = 3;
   private static final int         SZR               = 4;
   private static final int         SNR               = 5;
   private static final int         SEZ               = 6;
   private static final int         SBN               = 7;
   private static final short       ALL_ONES          = (short) 0177777;
   private static final short       SOFTWARE_BOOT     = (short) 0100000;
   private static final short       ORBIT             = (short) 4;
   private static final short       TRIDENT_OUTPUT    = (short) 020;
   private static final short       TRIDENT_INPUT     = (short) 040;
   private static final short       ETHERNET_COMMANDS = (short) 3;
   private static final int         LREG              = 0;
   private static final Word16Field BUS_0             = new Word16Field(15, 1);
   private static final Word16Field BUS_5_TO_7        = new Word16Field(8, 3);
   private static final Word16Field BUS_15            = new Word16Field(0, 1);
   private static final Word16Field IR_0              = new Word16Field(15, 1);
   private static final Word16Field IR_1_TO_2         = new Word16Field(13, 2);
   private static final Word16Field IR_3_TO_4         = new Word16Field(11, 2);
   private static final Word16Field IR_3_TO_7         = new Word16Field(8, 5);
   private static final Word16Field IR_4_TO_7         = new Word16Field(8, 4);
   private static final Word16Field IR_5              = new Word16Field(10, 1);
   private static final Word16Field IR_5_TO_7         = new Word16Field(8, 3);
   private static final Word16Field IR_6_TO_7         = new Word16Field(8, 2);
   private static final Word16Field IR_8              = new Word16Field(7, 1);
   private static final Word16Field IR_8_TO_9         = new Word16Field(6, 2);
   private static final Word16Field IR_8_TO_15        = new Word16Field(0, 8);
   private static final Word16Field IR_10_TO_11       = new Word16Field(4, 2);
   private static final Word16Field IR_12             = new Word16Field(3, 1);
   private static final Word16Field IR_13_TO_15       = new Word16Field(0, 3);

   private ControlMemoryConfiguration _configuration;
   private final Shifter              _shifter;
   private NoEthernetInterface        _noEthernet;
   private EthernetInterface          _ethernet;
   private boolean                    _softwareBootRequested;
   private int                        _sRegisterBank;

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
      final boolean carryIn = carryOfFunction(registers.ir(), carryOfCY(registers.ir(), registers.carry()), registers.aluc0());
      final short   result  = _shifter.rotate(instruction.f1(), registers.l(), carryIn);
      final boolean carry   = _shifter.rotatedCarry(instruction.f1(), registers.l(), carryIn);
      registers.loadSKIP(skips(registers.ir(), result, carry));
      if (!EmulatorFunctions.IR_12.isSetIn(registers.ir())) {
         registers.loadR(rsel(instruction, registers), result);
         registers.loadCARRY(carry);
      }
   }

   private void doMagicShifts(final MicroInstruction instruction, Registers registers) {
      if (instruction.bs() == BusSource.LOAD_R && !instruction.readsConstant()) {
         registers.loadR(rsel(instruction, registers), _shifter.magic(instruction.f1(), registers.l(), registers.t()));
      }
   }

   private boolean skips(short ir, short result, boolean carry) {
      switch (EmulatorFunctions.IR_13_TO_15.extractFrom(ir)) {
      case EmulatorFunctions.SKP:
         return true;
      case EmulatorFunctions.SZC:
         return !carry;
      case EmulatorFunctions.SNC:
         return carry;
      case EmulatorFunctions.SZR:
         return (result & 0xFFFF) == 0;
      case EmulatorFunctions.SNR:
         return (result & 0xFFFF) != 0;
      case EmulatorFunctions.SEZ:
         return (result & 0xFFFF) == 0 || !carry;
      case EmulatorFunctions.SBN:
         return (result & 0xFFFF) != 0 && carry;
      default:
         return false;
      }
   }

   private boolean carryOfCY(short ir, boolean carry) {
      switch (EmulatorFunctions.IR_10_TO_11.extractFrom(ir)) {
      case EmulatorFunctions.CY_Z:
         return false;
      case EmulatorFunctions.CY_O:
         return true;
      case EmulatorFunctions.CY_C:
         return !carry;
      default:
         return carry;
      }
   }

   private boolean carryOfFunction(short ir, boolean carry, boolean aluc0) {
      switch (EmulatorFunctions.IR_5_TO_7.extractFrom(ir)) {
      case EmulatorFunctions.COM:
      case EmulatorFunctions.MOV:
      case EmulatorFunctions.AND:
         return carry;
      default:
         return carry != aluc0;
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
      switch (EmulatorFunctions.IR_1_TO_2.extractFrom(ir)) {
      case EmulatorFunctions.JUMP_GROUP:
         return EmulatorFunctions.IR_3_TO_4.extractFrom(ir);
      case EmulatorFunctions.LDA:
         return EmulatorFunctions.LDA_DISPATCH;
      case EmulatorFunctions.STA:
         return EmulatorFunctions.STA_DISPATCH;
      default:
         return idispOfIR4To7(EmulatorFunctions.IR_4_TO_7.extractFrom(ir));
      }
   }

   private int idispOfIR4To7(int ir4To7) {
      switch (ir4To7) {
      case 0:
         return 1;
      case 1:
         return 0;
      case EmulatorFunctions.CONVERT_IR_4_TO_7:
         return EmulatorFunctions.CONVERT_DISPATCH;
      case EmulatorFunctions.CONVERT_DISPATCH:
         return EmulatorFunctions.CONVERT_IR_4_TO_7;
      default:
         return ir4To7;
      }
   }

   private int shComplement(short ir) {
      return EmulatorFunctions.SH_COMPLEMENT - EmulatorFunctions.IR_8_TO_9.extractFrom(ir);
   }

   private int acsource(short ir) {
      if (EmulatorFunctions.IR_0.isSetIn(ir)) {
         return shComplement(ir);
      }
      if (EmulatorFunctions.IR_1_TO_2.extractFrom(ir) != EmulatorFunctions.AUGMENTED) {
         return EmulatorFunctions.IR_5.extractFrom(ir);
      }
      return acsourceOfIR3To7(EmulatorFunctions.IR_3_TO_7.extractFrom(ir));
   }

   private int acsourceOfIR3To7(int ir3To7) {
      switch (ir3To7) {
      case EmulatorFunctions.CYCLE:
         return 2;
      case 1:
         return 5;
      case EmulatorFunctions.NOPAR:
         return 3;
      case 3:
         return 6;
      case 4:
         return 7;
      case EmulatorFunctions.JSRII:
      case EmulatorFunctions.JSRIS:
         return 4;
      case EmulatorFunctions.CONVERT_IR_3_TO_7:
         return 1;
      case EmulatorFunctions.SWAT:
         return EmulatorFunctions.SWAT_DISPATCH;
      default:
         return EmulatorFunctions.TRAP_DISPATCH;
      }
   }

   private void startf(short bus) {
      if ((bus & 0xFFFF & (EmulatorFunctions.SOFTWARE_BOOT & 0xFFFF)) != 0) {
         _softwareBootRequested = true;
      }
      if ((bus & 0xFFFF) == (EmulatorFunctions.ORBIT & 0xFFFF) || (bus & 0xFFFF) == (EmulatorFunctions.TRIDENT_OUTPUT & 0xFFFF)
            || (bus & 0xFFFF) == (EmulatorFunctions.TRIDENT_INPUT & 0xFFFF)) {
         throw new RuntimeException("STARTF for the Orbit and the Trident not emulated yet");
      }
      if ((bus & 0xFFFF) >= 1 && (bus & 0xFFFF) <= (EmulatorFunctions.ETHERNET_COMMANDS & 0xFFFF)) {
         _ethernet.startf(bus);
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

   public EmulatorFunctions(ControlMemoryConfiguration configuration) {
      _configuration         = configuration;
      _shifter               = new Shifter();
      _noEthernet            = new NoEthernetInterface();
      _ethernet              = _noEthernet;
      _softwareBootRequested = false;
      _sRegisterBank         = 0;
   }

   public final void configure(ControlMemoryConfiguration configuration) {
      _configuration = configuration;
   }

   public final void connectEthernet(EthernetInterface ethernet) {
      _ethernet = ethernet;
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
      if (instruction.bs() == EmulatorFunctions.LOAD_SLOCATION) {
         loadableRegisters.loadS(_sRegisterBank, instruction.rsel(), loadableRegisters.m());
         return EmulatorFunctions.ALL_ONES;
      }
      if (instruction.rsel() == EmulatorFunctions.LREG) {
         return loadableRegisters.m();
      }
      return loadableRegisters.s(_sRegisterBank, instruction.rsel());
   }

   @Override
   public short f1BusSource(final MicroInstruction instruction) {
      return instruction.f1() == EmulatorFunctions.RSNF ? _ethernet.rsnf() : EmulatorFunctions.ALL_ONES;
   }

   @Override
   public void executeF1(SpecialFunction1 f1, short bus) {
      if (f1 == EmulatorFunctions.ESRB) {
         _sRegisterBank = _configuration.sRegisterBank(bus);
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

   public final short disp(short ir) {
      final int displacement = EmulatorFunctions.IR_8_TO_15.extractFrom(ir);
      if (EmulatorFunctions.IR_6_TO_7.extractFrom(ir) == 0 || !EmulatorFunctions.IR_8.isSetIn(ir)) {
         return Word16.fromInt(displacement);
      }
      return Word16.fromInt(EmulatorFunctions.BUS_0_TO_7 | displacement);
   }

   public final boolean isSoftwareBootRequested() {
      return _softwareBootRequested;
   }

   public final void clearSoftwareBootRequest() {
      _softwareBootRequested = false;
   }

   public final void resetSRegisterBank() {
      _sRegisterBank = 0;
   }

   public void dispose() {
   }

}
