package com.consultar.interim.ethernet;

import com.consultar.interim.cpu.AddressModifier;
import com.consultar.interim.cpu.BusSource;
import com.consultar.interim.cpu.MicroInstruction;
import com.consultar.interim.cpu.Registers;
import com.consultar.interim.cpu.SpecialFunction1;
import com.consultar.interim.cpu.SpecialFunction2;
import com.consultar.interim.cpu.TaskAnswers;
import com.consultar.interim.cpu.TaskSpecificFunctions;
import com.consultar.interim.words.Word16;

public class EthernetFunctions implements TaskSpecificFunctions {

   private static final int IOCMD_SHIFT = 2;

   private final EthernetController _controller;

   private int ebfct() {
      return (_controller.post() ? AddressModifier.NEXT_7 : AddressModifier.NONE)
            | (_controller.collision() ? AddressModifier.NEXT_6 : AddressModifier.NONE);
   }

   private short busAND(final MicroInstruction instruction) {
      if (instruction.f1() == EthernetFunctions.EILFCT) {
         return _controller.lookInputFIFO();
      }
      if (instruction.f1() == EthernetFunctions.EPFCT) {
         return _controller.status();
      }
      return Word16.ALL_ONES;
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
      return !instruction.hasTaskSpecificBS() || instruction.bs() == EthernetFunctions.EIDFCT;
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
      return _controller.readInputFIFO();
   }

   @Override
   public int executeF1(SpecialFunction1 f1, short bus) {
      if (f1 == EthernetFunctions.EPFCT) {
         _controller.resetInterface();
      }
      else if (f1 == EthernetFunctions.EWFCT) {
         _controller.enableCountdownWakeup();
      }
      return AddressModifier.NONE;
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
         return _controller.fifoEmpty() ? AddressModifier.NONE : AddressModifier.NEXT_7;
      }
      else if (f2 == EthernetFunctions.EISFCT) {
         _controller.startInput();
      }
      return AddressModifier.NONE;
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
