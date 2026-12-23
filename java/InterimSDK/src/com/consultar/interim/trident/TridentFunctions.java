package com.consultar.interim.trident;

import com.consultar.interim.cpu.AddressModifier;
import com.consultar.interim.cpu.BusSource;
import com.consultar.interim.cpu.MicroInstruction;
import com.consultar.interim.cpu.RAMRelatedFunctions;
import com.consultar.interim.cpu.Registers;
import com.consultar.interim.cpu.SpecialFunction1;
import com.consultar.interim.cpu.SpecialFunction2;
import com.consultar.interim.cpu.TaskAnswers;
import com.consultar.interim.cpu.TaskSpecificFunctions;
import com.consultar.interim.words.Word16;

public abstract class TridentFunctions implements TaskSpecificFunctions {

   private boolean isEmulated(SpecialFunction1 f1) {
      return RAMRelatedFunctions.isRAMRelated(f1);
   }

   private boolean isEmulated(SpecialFunction2 f2) {
      return f2 != SpecialFunction2.TASK_SPECIFIC_11;
   }

   protected final TridentController _controller;

   protected final short busAND(final MicroInstruction instruction) {
      if (instruction.f2() == TridentFunctions.STATUS) {
         return _controller.status();
      }
      if (instruction.f2() == SpecialFunction2.LOAD_MD && instruction.bs() == BusSource.NONE) {
         return _controller.takeInput();
      }
      return Word16.ALL_ONES;
   }

   public static final SpecialFunction2 STATUS  = SpecialFunction2.TASK_SPECIFIC_10;
   public static final SpecialFunction2 KTAG    = SpecialFunction2.TASK_SPECIFIC_12;
   public static final SpecialFunction2 KDTA    = SpecialFunction2.TASK_SPECIFIC_13;
   public static final SpecialFunction2 WAIT    = SpecialFunction2.TASK_SPECIFIC_14;
   public static final SpecialFunction2 WAIT_15 = SpecialFunction2.TASK_SPECIFIC_15;
   public static final SpecialFunction2 RESET   = SpecialFunction2.TASK_SPECIFIC_16;
   public static final SpecialFunction2 EMPTY   = SpecialFunction2.TASK_SPECIFIC_17;

   public TridentFunctions(TridentController controller) {
      _controller = controller;
   }

   @Override
   public boolean isEmulated(final MicroInstruction instruction) {
      return (!instruction.hasTaskSpecificF1() || isEmulated(instruction.f1())) && (!instruction.hasTaskSpecificF2() || isEmulated(instruction.f2()));
   }

   @Override
   public void answer(final MicroInstruction instruction, final Registers registers, TaskAnswers answers) {
      if (!isEmulated(instruction)) {
         answers.refuse();
         return;
      }
      answers.andOntoTheBUS(busAND(instruction));
   }

   @Override
   public short executeBS(final MicroInstruction instruction, Registers loadableRegisters) {
      throw new RuntimeException("the RAM board's S registers are the Trident tasks' task-specific bus sources, as they are RAM-related tasks");
   }

   @Override
   public int executeF1(SpecialFunction1 f1, short bus) {
      throw new RuntimeException("the Trident tasks define no task-specific F1");
   }

   @Override
   public int executeF2(final MicroInstruction instruction, short bus, Registers loadableRegisters) {
      final SpecialFunction2 f2 = instruction.f2();
      if (f2 == TridentFunctions.KTAG) {
         _controller.loadTag(bus);
      }
      if (f2 == TridentFunctions.KDTA) {
         _controller.loadData(bus);
      }
      if (f2 == TridentFunctions.WAIT || f2 == TridentFunctions.WAIT_15) {
         _controller.waitForSector();
      }
      if (f2 == TridentFunctions.RESET) {
         _controller.resetInputAndErrors();
      }
      if (f2 == TridentFunctions.EMPTY) {
         _controller.waitForEmpty();
      }
      return AddressModifier.NONE;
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
