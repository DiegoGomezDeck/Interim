package com.consultar.interim.activity;

import com.consultar.interim.cpu.MicroInstruction;
import com.consultar.interim.cpu.Registers;
import com.consultar.interim.cpu.SpecialFunction1;
import com.consultar.interim.cpu.TaskAnswers;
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
   public void answer(final MicroInstruction instruction, final Registers registers, TaskAnswers answers) {
      _functions.answer(instruction, registers, answers);
   }

   @Override
   public short executeBS(final MicroInstruction instruction, Registers loadableRegisters) {
      return _functions.executeBS(instruction, loadableRegisters);
   }

   @Override
   public int executeF1(SpecialFunction1 f1, short bus) {
      return _functions.executeF1(f1, bus);
   }

   @Override
   public int executeF2(final MicroInstruction instruction, short bus, Registers loadableRegisters) {
      return _functions.executeF2(instruction, bus, loadableRegisters);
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
