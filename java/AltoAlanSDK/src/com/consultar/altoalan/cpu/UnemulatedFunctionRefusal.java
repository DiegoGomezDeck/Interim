package com.consultar.altoalan.cpu;

import com.consultar.altoalan.words.Octal;

public class UnemulatedFunctionRefusal {

   private final TaskSpecificFunctions _functions;
   private final Task                  _task;
   private final int                   _mpc;

   private String refusedFields(final MicroInstruction instruction) {
      String fields = "";
      if (instruction.hasTaskSpecificBS() && refuses(instruction.bsAlone())) {
         fields = listed(fields, "BS " + MicrocodeNames.bs(_task, instruction.bs()));
      }
      if (refuses(instruction.f1Alone())) {
         fields = listed(fields, "F1 " + MicrocodeNames.f1(_task, instruction.f1()));
      }
      if (refuses(instruction.f2Alone())) {
         fields = listed(fields, "F2 " + MicrocodeNames.f2(_task, instruction.f2()));
      }
      return fields;
   }

   private boolean refuses(final MicroInstruction fieldAlone) {
      return !_functions.isEmulated(fieldAlone);
   }

   private String listed(final String fields, final String field) {
      if (fields.isEmpty()) {
         return field;
      }
      return fields + ", " + field;
   }

   public UnemulatedFunctionRefusal(TaskSpecificFunctions functions, Task task, int mpc) {
      _functions = functions;
      _task      = task;
      _mpc       = mpc;
   }

   public final String message(final MicroInstruction instruction) {
      return "task " + Octal.text(_task.getValue()) + " (" + MicrocodeNames.task(_task) + ") mpc " + Octal.text(_mpc) + ": "
            + refusedFields(instruction) + " not emulated yet";
   }

   public void dispose() {
   }

}
