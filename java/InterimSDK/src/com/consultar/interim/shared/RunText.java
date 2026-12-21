package com.consultar.interim.shared;

public class RunText {

   private static final String SEPARATOR = " \u00b7 ";

   private static String pack(int unit, final String path) {
      final String file = path.isEmpty() ? "none" : path.substring(path.lastIndexOf('/') + 1);
      return "drive " + String.valueOf(unit) + ": " + file;
   }

   public static String details(final Run run) {
      final String drive1 = run.hasDrive1() ? RunText.SEPARATOR + RunText.pack(1, run.drive1()) : "";
      return run.systemName() + RunText.SEPARATOR + run.controlRAM() + " control RAM" + RunText.SEPARATOR + RunText.pack(0, run.drive0()) + drive1;
   }

   public void dispose() {
   }

}
