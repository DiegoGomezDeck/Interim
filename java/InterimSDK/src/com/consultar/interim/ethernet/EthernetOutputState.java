package com.consultar.interim.ethernet;

public enum EthernetOutputState {

   TRANSMITTER_OFF,
   TRANSMITTER_DEFERRING,
   TRANSMITTING_DATA,
   TRANSMITTING_CRC;

   public int getValue() {
      return ordinal();
   }

   public static EthernetOutputState forValue(final int value) {
      return VALUES[value];
   }

   private static final EthernetOutputState[] VALUES = values();

}
