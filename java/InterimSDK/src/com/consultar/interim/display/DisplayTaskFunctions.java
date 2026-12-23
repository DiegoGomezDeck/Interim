package com.consultar.interim.display;

import com.consultar.interim.cpu.AddressModifier;
import com.consultar.interim.cpu.Bus;
import com.consultar.interim.cpu.MicroInstruction;
import com.consultar.interim.cpu.Registers;
import com.consultar.interim.cpu.SpecialFunction1;
import com.consultar.interim.cpu.SpecialFunction2;
import com.consultar.interim.cpu.TaskSpecificFunctions;
import com.consultar.interim.microcode.Task;
import com.consultar.interim.words.Word16;

public abstract class DisplayTaskFunctions implements TaskSpecificFunctions {

   private final Task _task;

   protected static final int ONE = 1;

   protected final DisplayController _controller;

   protected abstract boolean definesF2(SpecialFunction2 f2);

   protected abstract int executeDefinedF2(final MicroInstruction instruction, short bus);

   protected final void removeWakeup() {
      _controller.removeWakeup(_task);
   }

   protected final int condition(boolean flag) {
      return flag ? DisplayTaskFunctions.ONE : AddressModifier.NONE;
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
      return Word16.ALL_ONES;
   }

   @Override
   public int executeF1(SpecialFunction1 f1, short bus) {
      return AddressModifier.NONE;
   }

   @Override
   public int executeF2(final MicroInstruction instruction, short bus, Registers loadableRegisters) {
      return definesF2(instruction.f2()) ? executeDefinedF2(instruction, bus) : AddressModifier.NONE;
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
