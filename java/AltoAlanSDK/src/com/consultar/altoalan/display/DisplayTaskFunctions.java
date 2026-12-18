package com.consultar.altoalan.display;

import com.consultar.altoalan.cpu.MicroInstruction;
import com.consultar.altoalan.cpu.Registers;
import com.consultar.altoalan.cpu.SpecialFunction1;
import com.consultar.altoalan.cpu.SpecialFunction2;
import com.consultar.altoalan.cpu.Task;
import com.consultar.altoalan.cpu.TaskSpecificFunctions;

public abstract class DisplayTaskFunctions implements TaskSpecificFunctions {

   private static final short ALL_ONES = (short) 0177777;

   private final Task _task;

   protected static final int NO_MODIFIER = 0;
   protected static final int ONE         = 1;

   protected final DisplayController _controller;

   protected abstract boolean definesF2(SpecialFunction2 f2);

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
      return !instruction.hasTaskSpecificBS() && !instruction.hasTaskSpecificF1()
            && (!instruction.hasTaskSpecificF2() || definesF2(instruction.f2()));
   }

   @Override
   public int rsel(final MicroInstruction instruction, final Registers registers) {
      return instruction.rsel();
   }

   @Override
   public short executeBS(final MicroInstruction instruction, Registers loadableRegisters) {
      throw new RuntimeException("the display tasks define no task-specific bus source");
   }

   @Override
   public short f1BusSource(final MicroInstruction instruction) {
      return DisplayTaskFunctions.ALL_ONES;
   }

   @Override
   public void executeF1(SpecialFunction1 f1, short bus) {
      throw new RuntimeException("the display tasks define no task-specific F1");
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
