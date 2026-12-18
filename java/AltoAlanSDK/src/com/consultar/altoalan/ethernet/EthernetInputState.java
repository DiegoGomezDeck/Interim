package com.consultar.altoalan.ethernet;

public enum EthernetInputState {

   RECEIVER_OFF,
   RECEIVER_WAITING,
   RECEIVING,
   RECEIVER_DONE;

   public int getValue() {
      return ordinal();
   }

   public static EthernetInputState forValue(final int value) {
      return VALUES[value];
   }

   private static final EthernetInputState[] VALUES = values();

}
