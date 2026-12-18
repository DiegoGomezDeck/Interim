package com.consultar.altoalan.cpu;

import com.consultar.altoalan.words.Word16Field;

public class ThreeKRAMConfiguration implements ControlMemoryConfiguration {

   private static final int         NEXT_1       = 0400;
   private static final int         NEXT_2       = 0200;
   private static final Word16Field BANKSEL      = new Word16Field(12, 2);
   private static final Word16Field BUS_12_TO_14 = new Word16Field(1, 3);

   private MicroInstructionBank switchModeWithNext1Clear(MicroInstructionBank bank, boolean next2) {
      if (!next2) {
         return bank == MicroInstructionBank.ROM0 ? MicroInstructionBank.RAM0 : MicroInstructionBank.ROM0;
      }
      return bank == MicroInstructionBank.RAM2 ? MicroInstructionBank.RAM1 : MicroInstructionBank.RAM2;
   }

   private MicroInstructionBank switchModeWithNext1Set(MicroInstructionBank bank, boolean next2) {
      if (bank == MicroInstructionBank.ROM0) {
         return next2 ? MicroInstructionBank.RAM0 : MicroInstructionBank.RAM1;
      }
      return bank == MicroInstructionBank.RAM0 ? MicroInstructionBank.RAM1 : MicroInstructionBank.RAM0;
   }

   @Override
   public MicroInstructionBank switchMode(MicroInstructionBank bank, int next) {
      final boolean next2 = (next & ThreeKRAMConfiguration.NEXT_2) != 0;
      if ((next & ThreeKRAMConfiguration.NEXT_1) == 0) {
         return switchModeWithNext1Clear(bank, next2);
      }
      return switchModeWithNext1Set(bank, next2);
   }

   @Override
   public int banksel(short aluOutput) {
      return ThreeKRAMConfiguration.BANKSEL.extractFrom(aluOutput);
   }

   @Override
   public int sRegisterBank(short bus) {
      return ThreeKRAMConfiguration.BUS_12_TO_14.extractFrom(bus);
   }

   public void dispose() {
   }

}
