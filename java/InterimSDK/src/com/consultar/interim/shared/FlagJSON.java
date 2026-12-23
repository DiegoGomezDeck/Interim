package com.consultar.interim.shared;

public class FlagJSON {

   public static boolean read(final String owner, final FlatJSONObject object, final String key) {
      if (!object.has(key)) {
         return false;
      }
      if (!object.isBoolean(key)) {
         throw new IllegalArgumentException(owner + " says " + key + " " + object.said(key) + ": it is true or false");
      }
      return object.flag(key);
   }

   public void dispose() {
   }

}
