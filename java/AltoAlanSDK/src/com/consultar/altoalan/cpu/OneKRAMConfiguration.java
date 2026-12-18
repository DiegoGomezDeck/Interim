package com.consultar.altoalan.cpu;

public class OneKRAMConfiguration implements ControlMemoryConfiguration {

   @Override
   public MicroInstructionBank switchMode(MicroInstructionBank bank, int next) {
      return bank == MicroInstructionBank.ROM0 ? MicroInstructionBank.RAM0 : MicroInstructionBank.ROM0;
   }

   @Override
   public int banksel(short aluOutput) {
      return 0;
   }

   @Override
   public int sRegisterBank(short bus) {
      return 0;
   }

   public void dispose() {
   }

}
