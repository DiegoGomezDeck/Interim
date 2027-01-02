package com.consultar.interim.shared;

public class CardLabelJSON {

   public static String read(final String owner, final FlatJSONObject object) {
      final String backport = BackportJSON.readLabel(owner, object);
      final String modern   = ModernJSON.readLabel(owner, object);
      if (!backport.isEmpty() && !modern.isEmpty()) {
         throw new IllegalArgumentException(owner + " says both backport and modern: a program is one or the other");
      }
      return modern.isEmpty() ? backport : modern;
   }

   public void dispose() {
   }

}
