package com.consultar.interim.ethernet;

public enum EthernetPacketEnd {

   WHOLE,
   BAD_CRC,
   INCOMPLETE;

   public int getValue() {
      return ordinal();
   }

   public static EthernetPacketEnd forValue(final int value) {
      return VALUES[value];
   }

   private static final EthernetPacketEnd[] VALUES = values();

}
