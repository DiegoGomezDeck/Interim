package com.consultar.interim.cpu;

import com.consultar.interim.microcode.Task;
import com.consultar.interim.words.Octal;

public class MicrocodeNames {

   private static boolean isDisk(Task task) {
      return task == Task.KSEC || task == Task.KWD;
   }

   private static boolean isTrident(Task task) {
      return task == Task.TRIDENT_OUTPUT || task == Task.TRIDENT_INPUT;
   }

   private static String emulatorBS(BusSource bs) {
      switch (bs) {
      case TASK_SPECIFIC_3:
         return "<-SLOCATION";
      case TASK_SPECIFIC_4:
         return "SLOCATION<-";
      default:
         return Octal.text(bs.getValue());
      }
   }

   private static String diskBS(BusSource bs) {
      switch (bs) {
      case TASK_SPECIFIC_3:
         return "<-KSTAT";
      case TASK_SPECIFIC_4:
         return "<-KDATA";
      default:
         return Octal.text(bs.getValue());
      }
   }

   private static String etherBS(BusSource bs) {
      switch (bs) {
      case TASK_SPECIFIC_4:
         return "EIDFCT";
      default:
         return Octal.text(bs.getValue());
      }
   }

   private static String emulatorF1(SpecialFunction1 f1) {
      switch (f1) {
      case TASK_SPECIFIC_10:
         return "SWMODE";
      case TASK_SPECIFIC_11:
         return "WRTRAM";
      case TASK_SPECIFIC_12:
         return "RDRAM";
      case TASK_SPECIFIC_13:
         return "RMR<-";
      case TASK_SPECIFIC_15:
         return "ESRB<-";
      case TASK_SPECIFIC_16:
         return "RSNF";
      case TASK_SPECIFIC_17:
         return "STARTF";
      default:
         return Octal.text(f1.getValue());
      }
   }

   private static String diskF1(SpecialFunction1 f1) {
      switch (f1) {
      case TASK_SPECIFIC_11:
         return "STROBE";
      case TASK_SPECIFIC_12:
         return "KSTAT<-";
      case TASK_SPECIFIC_13:
         return "INCRECNO";
      case TASK_SPECIFIC_14:
         return "CLRSTAT";
      case TASK_SPECIFIC_15:
         return "KCOMM<-";
      case TASK_SPECIFIC_16:
         return "KADR<-";
      case TASK_SPECIFIC_17:
         return "KDATA<-";
      default:
         return Octal.text(f1.getValue());
      }
   }

   private static String etherF1(SpecialFunction1 f1) {
      switch (f1) {
      case TASK_SPECIFIC_13:
         return "EILFCT";
      case TASK_SPECIFIC_14:
         return "EPFCT";
      case TASK_SPECIFIC_15:
         return "EWFCT";
      default:
         return Octal.text(f1.getValue());
      }
   }

   private static String emulatorF2(SpecialFunction2 f2) {
      switch (f2) {
      case TASK_SPECIFIC_10:
         return "BUSODD";
      case TASK_SPECIFIC_11:
         return "MAGIC";
      case TASK_SPECIFIC_12:
         return "DNS<-";
      case TASK_SPECIFIC_13:
         return "ACDEST";
      case TASK_SPECIFIC_14:
         return "IR<-";
      case TASK_SPECIFIC_15:
         return "IDISP";
      case TASK_SPECIFIC_16:
         return "ACSOURCE";
      default:
         return Octal.text(f2.getValue());
      }
   }

   private static String diskF2(SpecialFunction2 f2) {
      switch (f2) {
      case TASK_SPECIFIC_10:
         return "INIT";
      case TASK_SPECIFIC_11:
         return "RWC";
      case TASK_SPECIFIC_12:
         return "RECNO";
      case TASK_SPECIFIC_13:
         return "XFRDAT";
      case TASK_SPECIFIC_14:
         return "SWRNRDY";
      case TASK_SPECIFIC_15:
         return "NFER";
      case TASK_SPECIFIC_16:
         return "STROBON";
      default:
         return Octal.text(f2.getValue());
      }
   }

   private static String etherF2(SpecialFunction2 f2) {
      switch (f2) {
      case TASK_SPECIFIC_10:
         return "EODFCT";
      case TASK_SPECIFIC_11:
         return "EOSFCT";
      case TASK_SPECIFIC_12:
         return "ERBFCT";
      case TASK_SPECIFIC_13:
         return "EEFCT";
      case TASK_SPECIFIC_14:
         return "EBFCT";
      case TASK_SPECIFIC_15:
         return "ECBFCT";
      case TASK_SPECIFIC_16:
         return "EISFCT";
      default:
         return Octal.text(f2.getValue());
      }
   }

   private static String dwtF2(SpecialFunction2 f2) {
      switch (f2) {
      case TASK_SPECIFIC_10:
         return "DDR<-";
      default:
         return Octal.text(f2.getValue());
      }
   }

   private static String curtF2(SpecialFunction2 f2) {
      switch (f2) {
      case TASK_SPECIFIC_10:
         return "XPREG<-";
      case TASK_SPECIFIC_11:
         return "CSR<-";
      default:
         return Octal.text(f2.getValue());
      }
   }

   private static String dhtF2(SpecialFunction2 f2) {
      switch (f2) {
      case TASK_SPECIFIC_10:
         return "EVENFIELD";
      case TASK_SPECIFIC_11:
         return "SETMODE";
      default:
         return Octal.text(f2.getValue());
      }
   }

   private static String dvtF2(SpecialFunction2 f2) {
      switch (f2) {
      case TASK_SPECIFIC_10:
         return "EVENFIELD";
      default:
         return Octal.text(f2.getValue());
      }
   }

   private static String tridentF2(SpecialFunction2 f2) {
      switch (f2) {
      case TASK_SPECIFIC_10:
         return "STATUS";
      case TASK_SPECIFIC_12:
         return "KTAG<-";
      case TASK_SPECIFIC_13:
         return "KDTA<-";
      case TASK_SPECIFIC_14:
         return "WAIT";
      case TASK_SPECIFIC_15:
         return "WAIT";
      case TASK_SPECIFIC_16:
         return "RESET";
      case TASK_SPECIFIC_17:
         return "EMPTY";
      default:
         return Octal.text(f2.getValue());
      }
   }

   public static String task(Task task) {
      switch (task) {
      case EMULATOR:
         return "emulator";
      case ORBIT:
         return "ORBIT";
      case TRIDENT_OUTPUT:
         return "TRIDENT OUT";
      case KSEC:
         return "KSEC";
      case ETHER:
         return "ETHER";
      case MRT:
         return "MRT";
      case DWT:
         return "DWT";
      case CURT:
         return "CURT";
      case DHT:
         return "DHT";
      case DVT:
         return "DVT";
      case PART:
         return "PART";
      case KWD:
         return "KWD";
      case TRIDENT_INPUT:
         return "TRIDENT IN";
      default:
         return "unused";
      }
   }

   public static String location(Task task, int mpc) {
      return "task " + Octal.text(task.getValue()) + " (" + MicrocodeNames.task(task) + ") mpc " + Octal.text(mpc);
   }

   public static String bs(Task task, BusSource bs) {
      if (task == Task.EMULATOR) {
         return MicrocodeNames.emulatorBS(bs);
      }
      if (MicrocodeNames.isDisk(task)) {
         return MicrocodeNames.diskBS(bs);
      }
      if (task == Task.ETHER) {
         return MicrocodeNames.etherBS(bs);
      }
      return Octal.text(bs.getValue());
   }

   public static String f1(Task task, SpecialFunction1 f1) {
      if (f1 == SpecialFunction1.BLOCK) {
         return "BLOCK";
      }
      if (task == Task.EMULATOR) {
         return MicrocodeNames.emulatorF1(f1);
      }
      if (MicrocodeNames.isDisk(task)) {
         return MicrocodeNames.diskF1(f1);
      }
      if (task == Task.ETHER) {
         return MicrocodeNames.etherF1(f1);
      }
      return Octal.text(f1.getValue());
   }

   public static String f2(Task task, SpecialFunction2 f2) {
      if (task == Task.EMULATOR) {
         return MicrocodeNames.emulatorF2(f2);
      }
      if (MicrocodeNames.isDisk(task)) {
         return MicrocodeNames.diskF2(f2);
      }
      if (task == Task.ETHER) {
         return MicrocodeNames.etherF2(f2);
      }
      if (task == Task.DWT) {
         return MicrocodeNames.dwtF2(f2);
      }
      if (task == Task.CURT) {
         return MicrocodeNames.curtF2(f2);
      }
      if (task == Task.DHT) {
         return MicrocodeNames.dhtF2(f2);
      }
      if (task == Task.DVT) {
         return MicrocodeNames.dvtF2(f2);
      }
      if (MicrocodeNames.isTrident(task)) {
         return MicrocodeNames.tridentF2(f2);
      }
      return Octal.text(f2.getValue());
   }

   public void dispose() {
   }

}
