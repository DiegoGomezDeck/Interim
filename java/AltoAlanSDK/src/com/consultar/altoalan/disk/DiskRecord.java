package com.consultar.altoalan.disk;

public enum DiskRecord {

   HEADER,
   LABEL,
   DATA;

   public int getValue() {
      return ordinal();
   }

   public static DiskRecord forValue(final int value) {
      return VALUES[value];
   }

   private static final DiskRecord[] VALUES = values();

}
