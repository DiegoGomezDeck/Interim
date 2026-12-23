package com.consultar.interim.orbit;

import com.consultar.interim.cpu.AddressModifier;
import com.consultar.interim.cpu.MicroInstruction;
import com.consultar.interim.cpu.Registers;
import com.consultar.interim.cpu.SpecialFunction1;
import com.consultar.interim.cpu.SpecialFunction2;
import com.consultar.interim.cpu.TaskAnswers;
import com.consultar.interim.cpu.TaskSpecificFunctions;
import com.consultar.interim.words.Word16;

public class OrbitFunctions implements TaskSpecificFunctions {

   private static final SpecialFunction2 UNDECODED_F2 = SpecialFunction2.TASK_SPECIFIC_17;

   private final OrbitController _orbit;

   private short busAND(final MicroInstruction instruction) {
      final SpecialFunction1 f1 = instruction.f1();
      if (f1 == OrbitFunctions.ORBITDWC) {
         return _orbit.deltaWC();
      }
      if (f1 == OrbitFunctions.ORBITDBCWID) {
         return _orbit.dbcWidthRead();
      }
      if (f1 == OrbitFunctions.ORBITDATA) {
         return _orbit.outputData();
      }
      if (f1 == OrbitFunctions.ORBITSTATUS) {
         return _orbit.status();
      }
      return Word16.ALL_ONES;
   }

   public static final SpecialFunction1 ORBITDWC       = SpecialFunction1.TASK_SPECIFIC_14;
   public static final SpecialFunction1 ORBITDBCWID    = SpecialFunction1.TASK_SPECIFIC_15;
   public static final SpecialFunction1 ORBITDATA      = SpecialFunction1.TASK_SPECIFIC_16;
   public static final SpecialFunction1 ORBITSTATUS    = SpecialFunction1.TASK_SPECIFIC_17;
   public static final SpecialFunction2 ORBITDBCWIDSET = SpecialFunction2.TASK_SPECIFIC_10;
   public static final SpecialFunction2 ORBITXY        = SpecialFunction2.TASK_SPECIFIC_11;
   public static final SpecialFunction2 ORBITHEIGHT    = SpecialFunction2.TASK_SPECIFIC_12;
   public static final SpecialFunction2 ORBITFONT      = SpecialFunction2.TASK_SPECIFIC_13;
   public static final SpecialFunction2 ORBITINK       = SpecialFunction2.TASK_SPECIFIC_14;
   public static final SpecialFunction2 ORBITCONTROL   = SpecialFunction2.TASK_SPECIFIC_15;
   public static final SpecialFunction2 ORBITROSCMD    = SpecialFunction2.TASK_SPECIFIC_16;

   public OrbitFunctions(OrbitController orbit) {
      _orbit = orbit;
   }

   @Override
   public boolean isEmulated(final MicroInstruction instruction) {
      return !instruction.hasTaskSpecificF2() || instruction.f2() != OrbitFunctions.UNDECODED_F2;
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
      throw new RuntimeException("the RAM board's S registers are the Orbit task's task-specific bus sources, as it is a RAM-related task");
   }

   @Override
   public int executeF1(SpecialFunction1 f1, short bus) {
      if (f1 == OrbitFunctions.ORBITSTATUS && !_orbit.iacs()) {
         return AddressModifier.NEXT_7;
      }
      return AddressModifier.NONE;
   }

   @Override
   public int executeF2(final MicroInstruction instruction, short bus, Registers loadableRegisters) {
      final SpecialFunction2 f2 = instruction.f2();
      if (f2 == OrbitFunctions.ORBITDBCWIDSET) {
         _orbit.dbcWidthSet(bus);
      }
      else if (f2 == OrbitFunctions.ORBITXY) {
         _orbit.xy(bus);
      }
      else if (f2 == OrbitFunctions.ORBITHEIGHT) {
         _orbit.height(bus);
         return _orbit.refresh() ? AddressModifier.NEXT_7 : AddressModifier.NONE;
      }
      else if (f2 == OrbitFunctions.ORBITFONT) {
         _orbit.fontData(bus);
      }
      else if (f2 == OrbitFunctions.ORBITINK) {
         _orbit.ink(bus);
      }
      else if (f2 == OrbitFunctions.ORBITCONTROL) {
         _orbit.control(bus);
      }
      else if (f2 == OrbitFunctions.ORBITROSCMD) {
         _orbit.rosCommand(bus);
      }
      return AddressModifier.NONE;
   }

   @Override
   public void block() {
      _orbit.block();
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
