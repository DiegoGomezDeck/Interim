package com.consultar.interim.ethernet;

import com.consultar.interim.cpu.BusSource;
import com.consultar.interim.cpu.MicroInstruction;
import com.consultar.interim.cpu.Registers;
import com.consultar.interim.cpu.SpecialFunction1;
import com.consultar.interim.cpu.SpecialFunction2;
import com.consultar.interim.cpu.TaskSpecificFunctions;

public class EthernetFunctions implements TaskSpecificFunctions {

   private static final short            ALL_ONES     = (short) 0177777;
   private static final int              NONE         = 0;
   private static final int              NEXT_7       = 4;
   private static final int              NEXT_6       = 010;
   private static final int              IOCMD_SHIFT  = 2;
   private static final SpecialFunction2 UNDECODED_F2 = SpecialFunction2.TASK_SPECIFIC_17;

   private final EthernetController _controller;

   private int ebfct() {
      final boolean attention = _controller.dataLate() || _controller.iocmd() != 0 || _controller.operationDone();
      return (attention ? EthernetFunctions.NEXT_7 : EthernetFunctions.NONE)
            | (_controller.collision() ? EthernetFunctions.NEXT_6 : EthernetFunctions.NONE);
   }

   public static final BusSource        EIDFCT = BusSource.TASK_SPECIFIC_4;
   public static final SpecialFunction1 EILFCT = SpecialFunction1.TASK_SPECIFIC_13;
   public static final SpecialFunction1 EPFCT  = SpecialFunction1.TASK_SPECIFIC_14;
   public static final SpecialFunction1 EWFCT  = SpecialFunction1.TASK_SPECIFIC_15;
   public static final SpecialFunction2 EODFCT = SpecialFunction2.TASK_SPECIFIC_10;
   public static final SpecialFunction2 EOSFCT = SpecialFunction2.TASK_SPECIFIC_11;
   public static final SpecialFunction2 ERBFCT = SpecialFunction2.TASK_SPECIFIC_12;
   public static final SpecialFunction2 EEFCT  = SpecialFunction2.TASK_SPECIFIC_13;
   public static final SpecialFunction2 EBFCT  = SpecialFunction2.TASK_SPECIFIC_14;
   public static final SpecialFunction2 ECBFCT = SpecialFunction2.TASK_SPECIFIC_15;
   public static final SpecialFunction2 EISFCT = SpecialFunction2.TASK_SPECIFIC_16;

   public EthernetFunctions(EthernetController controller) {
      _controller = controller;
   }

   @Override
   public boolean isEmulated(final MicroInstruction instruction) {
      final boolean bsEmulated = !instruction.hasTaskSpecificBS() || instruction.bs() == EthernetFunctions.EIDFCT;
      final boolean f1Emulated = !instruction.hasTaskSpecificF1() || instruction.f1() == EthernetFunctions.EILFCT
            || instruction.f1() == EthernetFunctions.EPFCT || instruction.f1() == EthernetFunctions.EWFCT;
      final boolean f2Emulated = !instruction.hasTaskSpecificF2() || instruction.f2() != EthernetFunctions.UNDECODED_F2;
      return bsEmulated && f1Emulated && f2Emulated;
   }

   @Override
   public int rsel(final MicroInstruction instruction, final Registers registers) {
      return instruction.rsel();
   }

   @Override
   public short executeBS(final MicroInstruction instruction, Registers loadableRegisters) {
      return _controller.readInputFIFO();
   }

   @Override
   public short f1BusSource(final MicroInstruction instruction) {
      if (instruction.f1() == EthernetFunctions.EILFCT) {
         return _controller.lookInputFIFO();
      }
      if (instruction.f1() == EthernetFunctions.EPFCT) {
         return _controller.status();
      }
      return EthernetFunctions.ALL_ONES;
   }

   @Override
   public void executeF1(SpecialFunction1 f1, short bus) {
      if (f1 == EthernetFunctions.EPFCT) {
         _controller.resetInterface();
      }
      else if (f1 == EthernetFunctions.EWFCT) {
         _controller.enableCountdownWakeup();
      }
   }

   @Override
   public int executeF2(final MicroInstruction instruction, short bus, Registers loadableRegisters) {
      final SpecialFunction2 f2 = instruction.f2();
      if (f2 == EthernetFunctions.EODFCT) {
         _controller.writeOutputFIFO(bus);
      }
      else if (f2 == EthernetFunctions.EOSFCT) {
         _controller.startOutput();
      }
      else if (f2 == EthernetFunctions.ERBFCT) {
         return _controller.iocmd() << EthernetFunctions.IOCMD_SHIFT;
      }
      else if (f2 == EthernetFunctions.EEFCT) {
         _controller.endTransmission();
      }
      else if (f2 == EthernetFunctions.EBFCT) {
         return ebfct();
      }
      else if (f2 == EthernetFunctions.ECBFCT) {
         return _controller.fifoEmpty() ? EthernetFunctions.NONE : EthernetFunctions.NEXT_7;
      }
      else if (f2 == EthernetFunctions.EISFCT) {
         _controller.startInput();
      }
      return EthernetFunctions.NONE;
   }

   @Override
   public boolean replacesLoadR(final MicroInstruction instruction) {
      return false;
   }

   @Override
   public void block() {
      _controller.blockEther();
   }

   @Override
   public void switchedTo() {
   }

   @Override
   public void executing() {
      _controller.etherRunning();
   }

   public void dispose() {
   }

}
