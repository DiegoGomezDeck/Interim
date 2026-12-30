package com.consultar.interim.host.activity;

import com.consultar.interim.cpu.MicrocodeNames;
import com.consultar.interim.microcode.Task;
import com.consultar.interim.words.Octal;
import java.util.Objects;

public class TaskTitle {

   public static String of(Task task) {
      switch (task) {
         case EMULATOR:
            return "emulator";
         case ORBIT:
            return "Orbit";
         case TRIDENT_OUTPUT:
            return "Trident output";
         case KSEC:
            return "disk sector";
         case ETHER:
            return "Ethernet";
         case MRT:
            return "memory refresh";
         case DWT:
            return "display word";
         case CURT:
            return "cursor";
         case DHT:
            return "display horizontal";
         case DVT:
            return "display vertical";
         case PART:
            return "parity";
         case KWD:
            return "disk word";
         case TRIDENT_INPUT:
            return "Trident input";
         default:
            return "task " + Octal.text(task.getValue());
      }
   }

   public static String nameOf(Task task) {
      return TaskTitle.isNamed(task) ? MicrocodeNames.task(task) : TaskTitle.of(task);
   }

   public static boolean isNamed(Task task) {
      return !Objects.equals(MicrocodeNames.task(task), "unused");
   }

   public void dispose() {
   }

}
