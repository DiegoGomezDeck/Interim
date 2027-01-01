package com.consultar.interim.host.room;

public enum DeviceKind {

   AUDIO_DAC,
   LOUDSPEAKER,
   DOVER,
   HYTYPE,
   FIRST_DIABLO,
   SECOND_DIABLO,
   TRIDENT_T80,
   TRIDENT_T300;

   public int getValue() {
      return ordinal();
   }

   public static DeviceKind forValue(final int value) {
      return VALUES[value];
   }

   private static final DeviceKind[] VALUES = values();

}
