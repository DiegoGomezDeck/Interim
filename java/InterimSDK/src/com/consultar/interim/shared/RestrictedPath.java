package com.consultar.interim.shared;

public class RestrictedPath {

   public static String in(final String folder, final String relative) {
      if (relative.isEmpty()) {
         return relative;
      }
      final boolean endsWithSlash = !folder.isEmpty() && folder.charAt(folder.length() - 1) == '/';
      return folder + (endsWithSlash ? "" : "/") + relative;
   }

   public static boolean isIn(final String folder, final String relative, ResourceFiles files) {
      return relative.isEmpty() || files.exists(RestrictedPath.in(folder, relative));
   }

   public void dispose() {
   }

}
