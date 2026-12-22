package com.consultar.interim.display;

import com.consultar.interim.cpu.Bus;
import com.consultar.interim.cpu.MicroInstruction;
import com.consultar.interim.cpu.Registers;
import com.consultar.interim.cpu.SpecialFunction1;
import com.consultar.interim.cpu.SpecialFunction2;
import com.consultar.interim.cpu.TaskSpecificFunctions;
import com.consultar.interim.microcode.Task;

public class DisplayTaskFunctions implements TaskSpecificFunctions {

   private static final short ALL_ONES = (short) 0177777;

   private final Task _task;

   protected static final int NO_MODIFIER = 0;
   protected static final int ONE         = 1;

   protected final DisplayController _controller;

   protected boolean definesF2(SpecialFunction2 f2) {
      return false;
   }

   protected int executeDefinedF2(final MicroInstruction instruction, short bus) {
      return DisplayTaskFunctions.NO_MODIFIER;
   }

   protected final void removeWakeup() {
      _controller.removeWakeup(_task);
   }

   protected final int condition(boolean flag) {
      return flag ? DisplayTaskFunctions.ONE : DisplayTaskFunctions.NO_MODIFIER;
   }

   public DisplayTaskFunctions(DisplayController controller, Task task) {
      _task       = task;
      _controller = controller;
   }

   @Override
   public boolean isEmulated(final MicroInstruction instruction) {
      return true;
   }

   @Override
   public int rsel(final MicroInstruction instruction, final Registers registers) {
      return instruction.rsel();
   }

   @Override
   public short executeBS(final MicroInstruction instruction, Registers loadableRegisters) {
      return Bus.UNDRIVEN;
   }

   @Override
   public short busAND(final MicroInstruction instruction) {
      return DisplayTaskFunctions.ALL_ONES;
   }

   @Override
   public int executeF1(SpecialFunction1 f1, short bus) {
      return DisplayTaskFunctions.NO_MODIFIER;
   }

   @Override
   public int executeF2(final MicroInstruction instruction, short bus, Registers loadableRegisters) {
      return definesF2(instruction.f2()) ? executeDefinedF2(instruction, bus) : DisplayTaskFunctions.NO_MODIFIER;
   }

   @Override
   public boolean replacesLoadR(final MicroInstruction instruction) {
      return false;
   }

   @Override
   public void block() {
      removeWakeup();
   }

   @Override
   public void switchedTo() {
   }

   @Override
   public void executing() {
   }

   public void dispose() {
   }

}
