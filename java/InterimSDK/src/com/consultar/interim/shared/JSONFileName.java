package com.consultar.interim.shared;

public class JSONFileName {

   private static final String SUFFIX = ".json";

   public static String nameOf(final String file) {
      return TextPrefix.upTo(file, file.lastIndexOf(JSONFileName.SUFFIX));
   }

   public static String fileOf(final String name) {
      return name + JSONFileName.SUFFIX;
   }

   public void dispose() {
   }

}
