package com.consultar.interim.memory;

public class MemoryOperations {

   public static boolean allows(MemoryOperation ready, MemoryOperation operation) {
      return ready.getValue() >= operation.getValue();
   }

   public void dispose() {
   }

}
