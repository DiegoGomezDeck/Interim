package com.consultar.interim.shared;

public class TextPrefix {

   public static String upTo(final String text, int end) {
      return end == -1 ? text : text.substring(0, 0 + end);
   }

   public void dispose() {
   }

}
