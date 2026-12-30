package com.consultar.interim.host.activity;

import com.consultar.interim.microcode.Task;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class TaskGroup {

   public static String of(Task task) {
      switch (task) {
         case EMULATOR:
            return "emulator";
         case KSEC:
         case KWD:
         case TRIDENT_OUTPUT:
         case TRIDENT_INPUT:
            return "disk";
         case ETHER:
            return "Ethernet";
         case MRT:
            return "memory refresh";
         case DWT:
         case CURT:
         case DHT:
         case DVT:
            return "display";
         default:
            return "other";
      }
   }

   public static List<String> all() {
      return new ArrayList<>(Arrays.asList(TaskGroup.of(Task.EMULATOR), TaskGroup.of(Task.DWT), TaskGroup.of(Task.MRT), TaskGroup.of(Task.KWD), TaskGroup.of(Task.ETHER), TaskGroup.of(Task.PART)));
   }

   public void dispose() {
   }

}
