package com.consultar.altoalan.disk;

import com.consultar.altoalan.cpu.BusSource;
import com.consultar.altoalan.cpu.MicroInstruction;
import com.consultar.altoalan.cpu.Registers;
import com.consultar.altoalan.cpu.SpecialFunction1;
import com.consultar.altoalan.cpu.SpecialFunction2;
import com.consultar.altoalan.cpu.TaskSpecificFunctions;

public abstract class DiskFunctions implements TaskSpecificFunctions {

   private static final SpecialFunction1 UNDEFINED_F1 = SpecialFunction1.TASK_SPECIFIC_10;
   private static final SpecialFunction2 UNDEFINED_F2 = SpecialFunction2.TASK_SPECIFIC_17;
   private static final short            ALL_ONES     = (short) 0177777;
   private static final int              NONE         = 0;
   private static final int              ONE          = 1;

   private int condition(boolean flag) {
      return flag ? DiskFunctions.ONE : DiskFunctions.NONE;
   }

   private int diskCondition(SpecialFunction2 f2) {
      if (f2 == DiskFunctions.INIT) {
         return DiskFunctions.NONE;
      }
      if (f2 == DiskFunctions.RWC) {
         return _controller.rwc();
      }
      if (f2 == DiskFunctions.RECNO) {
         return _controller.recno();
      }
      if (f2 == DiskFunctions.XFRDAT) {
         return condition(_controller.xfrdat());
      }
      if (f2 == DiskFunctions.SWRNRDY) {
         return condition(_controller.swrnrdy());
      }
      if (f2 == DiskFunctions.NFER) {
         return condition(_controller.nfer());
      }
      if (f2 == DiskFunctions.STROBON) {
         return condition(_controller.strobon());
      }
      throw new RuntimeException("disk F2 not emulated yet");
   }

   protected final DiskController _controller;

   protected abstract int initModifier();

   public static final SpecialFunction1 STROBE     = SpecialFunction1.TASK_SPECIFIC_11;
   public static final SpecialFunction1 LOAD_KSTAT = SpecialFunction1.TASK_SPECIFIC_12;
   public static final SpecialFunction1 INCRECNO   = SpecialFunction1.TASK_SPECIFIC_13;
   public static final SpecialFunction1 CLRSTAT    = SpecialFunction1.TASK_SPECIFIC_14;
   public static final SpecialFunction1 LOAD_KCOMM = SpecialFunction1.TASK_SPECIFIC_15;
   public static final SpecialFunction1 LOAD_KADR  = SpecialFunction1.TASK_SPECIFIC_16;
   public static final SpecialFunction1 LOAD_KDATA = SpecialFunction1.TASK_SPECIFIC_17;
   public static final SpecialFunction2 INIT       = SpecialFunction2.TASK_SPECIFIC_10;
   public static final SpecialFunction2 RWC        = SpecialFunction2.TASK_SPECIFIC_11;
   public static final SpecialFunction2 RECNO      = SpecialFunction2.TASK_SPECIFIC_12;
   public static final SpecialFunction2 XFRDAT     = SpecialFunction2.TASK_SPECIFIC_13;
   public static final SpecialFunction2 SWRNRDY    = SpecialFunction2.TASK_SPECIFIC_14;
   public static final SpecialFunction2 NFER       = SpecialFunction2.TASK_SPECIFIC_15;
   public static final SpecialFunction2 STROBON    = SpecialFunction2.TASK_SPECIFIC_16;
   public static final BusSource        READ_KSTAT = BusSource.TASK_SPECIFIC_3;
   public static final BusSource        READ_KDATA = BusSource.TASK_SPECIFIC_4;

   public DiskFunctions(DiskController controller) {
      _controller = controller;
   }

   @Override
   public boolean isEmulated(final MicroInstruction instruction) {
      return instruction.f1() != DiskFunctions.UNDEFINED_F1 && instruction.f2() != DiskFunctions.UNDEFINED_F2;
   }

   @Override
   public int rsel(final MicroInstruction instruction, final Registers registers) {
      return instruction.rsel();
   }

   @Override
   public short executeBS(final MicroInstruction instruction, Registers loadableRegisters) {
      return instruction.bs() == DiskFunctions.READ_KSTAT ? _controller.kstat() : _controller.kdata();
   }

   @Override
   public short f1BusSource(final MicroInstruction instruction) {
      return DiskFunctions.ALL_ONES;
   }

   @Override
   public void executeF1(SpecialFunction1 f1, short bus) {
      if (f1 == DiskFunctions.LOAD_KDATA) {
         _controller.loadKDATA(bus);
      }
      else if (f1 == DiskFunctions.LOAD_KADR) {
         _controller.loadKADR(bus);
      }
      else if (f1 == DiskFunctions.LOAD_KCOMM) {
         _controller.loadKCOMM(bus);
      }
      else if (f1 == DiskFunctions.CLRSTAT) {
         _controller.clrstat();
      }
      else if (f1 == DiskFunctions.INCRECNO) {
         _controller.increcno();
      }
      else if (f1 == DiskFunctions.LOAD_KSTAT) {
         _controller.loadKSTAT(bus);
      }
      else if (f1 == DiskFunctions.STROBE) {
         _controller.strobe();
      }
      else {
         throw new RuntimeException("disk F1 not emulated yet");
      }
   }

   @Override
   public int executeF2(final MicroInstruction instruction, short bus, Registers loadableRegisters) {
      return initModifier() | diskCondition(instruction.f2());
   }

   @Override
   public void executing() {
   }

   @Override
   public boolean replacesLoadR(final MicroInstruction instruction) {
      return false;
   }

   public void dispose() {
   }

}
