package com.consultar.interim.activity;

import com.consultar.interim.cpu.MicroInstruction;
import com.consultar.interim.cpu.Registers;
import com.consultar.interim.cpu.SpecialFunction1;
import com.consultar.interim.cpu.TaskSpecificFunctions;
import com.consultar.interim.microcode.Task;

public class CountingTaskSpecificFunctions implements TaskSpecificFunctions {

   private final TaskSpecificFunctions _functions;
   private final Task                  _task;
   private final TaskActivity          _activity;

   public CountingTaskSpecificFunctions(TaskSpecificFunctions functions, Task task, TaskActivity activity) {
      _functions = functions;
      _task      = task;
      _activity  = activity;
   }

   @Override
   public boolean isEmulated(final MicroInstruction instruction) {
      return _functions.isEmulated(instruction);
   }

   @Override
   public int rsel(final MicroInstruction instruction, final Registers registers) {
      return _functions.rsel(instruction, registers);
   }

   @Override
   public short executeBS(final MicroInstruction instruction, Registers loadableRegisters) {
      return _functions.executeBS(instruction, loadableRegisters);
   }

   @Override
   public short f1BusSource(final MicroInstruction instruction) {
      return _functions.f1BusSource(instruction);
   }

   @Override
   public void executeF1(SpecialFunction1 f1, short bus) {
      _functions.executeF1(f1, bus);
   }

   @Override
   public int executeF2(final MicroInstruction instruction, short bus, Registers loadableRegisters) {
      return _functions.executeF2(instruction, bus, loadableRegisters);
   }

   @Override
   public boolean replacesLoadR(final MicroInstruction instruction) {
      return _functions.replacesLoadR(instruction);
   }

   @Override
   public void block() {
      _functions.block();
   }

   @Override
   public void switchedTo() {
      _functions.switchedTo();
   }

   @Override
   public void executing() {
      _functions.executing();
      _activity.countCycle(_task);
   }

   public void dispose() {
   }

}
