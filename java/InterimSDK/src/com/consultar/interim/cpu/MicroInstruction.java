package com.consultar.interim.cpu;

import com.consultar.interim.memory.MemoryOperation;

public class MicroInstruction {

   private static final int                   F1_HIGH_ORDER_BIT      = 0x00080000;
   private static final int                   F2_HIGH_ORDER_BIT      = 0x00008000;
   private static final int                   LOAD_L_BIT             = 0x00000400;
   public static final int                    INVERTED_BITS          = MicroInstruction.F1_HIGH_ORDER_BIT | MicroInstruction.F2_HIGH_ORDER_BIT
         | MicroInstruction.LOAD_L_BIT;
   private static final int                   BS_WIDTH               = 3;
   private static final int                   R37                    = 037;
   private static final SpecialFunction1      FIRST_TASK_SPECIFIC_F1 = SpecialFunction1.TASK_SPECIFIC_10;
   private static final SpecialFunction2      FIRST_TASK_SPECIFIC_F2 = SpecialFunction2.TASK_SPECIFIC_10;
   private static final MicroInstructionField RSEL                   = new MicroInstructionField(27, 5);
   private static final MicroInstructionField ALUF                   = new MicroInstructionField(23, 4);
   private static final MicroInstructionField BS                     = new MicroInstructionField(20, MicroInstruction.BS_WIDTH);
   private static final MicroInstructionField F1                     = new MicroInstructionField(16, 4);
   private static final MicroInstructionField F2                     = new MicroInstructionField(12, 4);
   private static final MicroInstructionField LOAD_T                 = new MicroInstructionField(11, 1);
   private static final MicroInstructionField LOAD_L                 = new MicroInstructionField(10, 1);
   private static final MicroInstructionField NEXT                   = new MicroInstructionField(0, 10);

   private final int              _word;
   private final int              _rsel;
   private final ALUFunction      _aluf;
   private final BusSource        _bs;
   private final SpecialFunction1 _f1;
   private final SpecialFunction2 _f2;
   private final boolean          _loadT;
   private final boolean          _loadL;
   private final int              _next;
   private final MemoryOperation  _memoryOperation;

   private static boolean decodesConstant(SpecialFunction1 f1, SpecialFunction2 f2) {
      return f1 == SpecialFunction1.CONSTANT || f2 == SpecialFunction2.CONSTANT;
   }

   private static MemoryOperation memoryOperationOf(SpecialFunction1 f1, SpecialFunction2 f2, BusSource bs) {
      if (f1 == SpecialFunction1.LOAD_MAR) {
         return MemoryOperation.LOAD_MAR;
      }
      if (bs == BusSource.READ_MD && !MicroInstruction.decodesConstant(f1, f2)) {
         return MemoryOperation.READ_MD;
      }
      return f2 == SpecialFunction2.LOAD_MD ? MemoryOperation.LOAD_MD : MemoryOperation.NONE;
   }

   public MicroInstruction(int word) {
      _word            = word;
      _rsel            = MicroInstruction.RSEL.extractFrom(word);
      _aluf            = ALUFunction.forValue(MicroInstruction.ALUF.extractFrom(word));
      _bs              = BusSource.forValue(MicroInstruction.BS.extractFrom(word));
      _f1              = SpecialFunction1.forValue(MicroInstruction.F1.extractFrom(word));
      _f2              = SpecialFunction2.forValue(MicroInstruction.F2.extractFrom(word));
      _loadT           = MicroInstruction.LOAD_T.isSetIn(word);
      _loadL           = MicroInstruction.LOAD_L.isSetIn(word);
      _next            = MicroInstruction.NEXT.extractFrom(word);
      _memoryOperation = MicroInstruction.memoryOperationOf(_f1, _f2, _bs);
   }

   public final int word() {
      return _word;
   }

   public final int rsel() {
      return _rsel;
   }

   public final ALUFunction aluf() {
      return _aluf;
   }

   public final BusSource bs() {
      return _bs;
   }

   public final SpecialFunction1 f1() {
      return _f1;
   }

   public final SpecialFunction2 f2() {
      return _f2;
   }

   public final boolean loadT() {
      return _loadT;
   }

   public final boolean loadL() {
      return _loadL;
   }

   public final int next() {
      return _next;
   }

   public final boolean hasTaskSpecificF1() {
      return _f1.getValue() >= MicroInstruction.FIRST_TASK_SPECIFIC_F1.getValue();
   }

   public final boolean hasTaskSpecificF2() {
      return _f2.getValue() >= MicroInstruction.FIRST_TASK_SPECIFIC_F2.getValue();
   }

   public final boolean readsConstant() {
      return MicroInstruction.decodesConstant(_f1, _f2);
   }

   public final boolean hasTaskSpecificBS() {
      return !readsConstant() && (_bs == BusSource.TASK_SPECIFIC_3 || _bs == BusSource.TASK_SPECIFIC_4);
   }

   public final boolean concernsItsTask() {
      return hasTaskSpecificF1() || hasTaskSpecificF2() || hasTaskSpecificBS() || _f2 == SpecialFunction2.LOAD_MD;
   }

   public final boolean loadsR() {
      return !readsConstant() && _bs == BusSource.LOAD_R;
   }

   public final boolean readsMD() {
      return !readsConstant() && _bs == BusSource.READ_MD;
   }

   public final boolean loadsMD() {
      return _f2 == SpecialFunction2.LOAD_MD && !startsReference();
   }

   public final boolean startsReference() {
      return _f1 == SpecialFunction1.LOAD_MAR;
   }

   public final boolean startsExtendedReference() {
      return startsReference() && _f2 == SpecialFunction2.LOAD_MD;
   }

   public final boolean startsRefresh() {
      return startsReference() && _rsel == MicroInstruction.R37;
   }

   public final MemoryOperation memoryOperation() {
      return _memoryOperation;
   }

   public final boolean switchesTask() {
      return _f1 == SpecialFunction1.TASK;
   }

   public final boolean loadTFromALU() {
      switch (aluf()) {
      case BUS:
      case BUS_OR_T:
      case BUS_PLUS_1:
      case BUS_MINUS_1:
      case BUS_PLUS_T_PLUS_1:
      case BUS_PLUS_SKIP:
      case BUS_DOT_T:
         return true;
      default:
         return false;
      }
   }

   public final int constantAddress() {
      return (rsel() << MicroInstruction.BS_WIDTH) | bs().getValue();
   }

   public final MicroInstruction bsAlone() {
      return new MicroInstruction(MicroInstruction.BS.wordOf(_bs.getValue()));
   }

   public final MicroInstruction f1Alone() {
      return new MicroInstruction(MicroInstruction.F1.wordOf(_f1.getValue()));
   }

   public final MicroInstruction f2Alone() {
      return new MicroInstruction(MicroInstruction.F2.wordOf(_f2.getValue()));
   }

   public void dispose() {
   }

}
