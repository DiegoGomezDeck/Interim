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
   private static final Word16Field BUS_0             = new Word16Field(15, 1);
   private static final Word16Field BUS_5_TO_7        = new Word16Field(8, 3);
   private static final Word16Field BUS_15            = new Word16Field(0, 1);
   private static final Word16Field IR_0              = new Word16Field(15, 1);
   private static final Word16Field IR_1_TO_2         = new Word16Field(13, 2);
   private static final Word16Field IR_3_TO_4         = new Word16Field(11, 2);
   private static final Word16Field IR_3_TO_7         = new Word16Field(8, 5);
   private static final Word16Field IR_4_TO_7         = new Word16Field(8, 4);
   private static final Word16Field IR_5              = new Word16Field(10, 1);
   private static final Word16Field IR_6_TO_7         = new Word16Field(8, 2);
   private static final Word16Field IR_8              = new Word16Field(7, 1);
   private static final Word16Field IR_8_TO_9         = new Word16Field(6, 2);
   private static final Word16Field IR_8_TO_15        = new Word16Field(0, 8);

   private boolean isEmulated(SpecialFunction2 f2) {
      return f2 == EmulatorFunctions.BUSODD || f2 == EmulatorFunctions.LOAD_IR || f2 == EmulatorFunctions.IDISP || f2 == EmulatorFunctions.ACSOURCE;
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

   public static final SpecialFunction2 BUSODD   = SpecialFunction2.TASK_SPECIFIC_10;
   public static final SpecialFunction2 LOAD_IR  = SpecialFunction2.TASK_SPECIFIC_14;
   public static final SpecialFunction2 IDISP    = SpecialFunction2.TASK_SPECIFIC_15;
   public static final SpecialFunction2 ACSOURCE = SpecialFunction2.TASK_SPECIFIC_16;

   @Override
   public boolean isEmulated(final MicroInstruction instruction) {
      return !instruction.hasTaskSpecificBS() && !instruction.hasTaskSpecificF1() && instruction.f1() != SpecialFunction1.BLOCK
            && (!instruction.hasTaskSpecificF2() || isEmulated(instruction.f2()));
   }

   @Override
   public int rsel(final MicroInstruction instruction, final Registers registers) {
      if (instruction.f2() == EmulatorFunctions.ACSOURCE) {
         return (instruction.rsel() & ~EmulatorFunctions.ACCUMULATOR_BITS)
               | (EmulatorFunctions.IR_1_TO_2.extractFrom(registers.ir()) ^ EmulatorFunctions.ACCUMULATOR_BITS);
      }
      return instruction.rsel();
   }

   @Override
   public short busSource(BusSource bs) {
      throw new RuntimeException("_SLOCATION and SLOCATION_ not emulated yet");
   }

   @Override
   public void executeF1(SpecialFunction1 f1, short bus) {
      throw new RuntimeException("the emulator's task-specific F1s not emulated yet");
   }

   @Override
   public int executeF2(SpecialFunction2 f2, short bus, Registers registers) {
      final int modifier = modify(f2, bus, registers.ir());
      if (f2 == EmulatorFunctions.LOAD_IR) {
         registers.loadIR(bus);
         registers.loadSKIP(false);
      }
      return modifier;
   }

   @Override
   public void block() {
      throw new RuntimeException("the emulator task cannot be blocked");
   }

   @Override
   public void switchedTo() {
   }

   public final short disp(short ir) {
      final int displacement = EmulatorFunctions.IR_8_TO_15.extractFrom(ir);
      if (EmulatorFunctions.IR_6_TO_7.extractFrom(ir) == 0 || !EmulatorFunctions.IR_8.isSetIn(ir)) {
         return Word16.fromInt(displacement);
      }
      return Word16.fromInt(EmulatorFunctions.BUS_0_TO_7 | displacement);
   }

   public void dispose() {
   }

}
