package com.consultar.interim.ethernet;

public enum EthernetCableEvent {

   SIGNAL_STARTED,
   SIGNAL_ENDED,
   PACKET_STARTED,
   PACKET_WORD,
   PACKET_ENDED,
   SIGNAL_CUT;

   public int getValue() {
      return ordinal();
   }

   public static EthernetCableEvent forValue(final int value) {
      return VALUES[value];
   }

   private static final EthernetCableEvent[] VALUES = values();

}
