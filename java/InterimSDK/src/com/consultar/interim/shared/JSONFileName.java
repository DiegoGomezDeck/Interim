package com.consultar.interim.shared;

public class JSONFileName {

   private static final String SUFFIX = ".json";

   public static String nameOf(final String file) {
      final int suffix = file.lastIndexOf(JSONFileName.SUFFIX);
      return suffix == -1 ? file : file.substring(0, 0 + suffix);
   }

   public static String fileOf(final String name) {
      return name + JSONFileName.SUFFIX;
   }

   public void dispose() {
   }

}
