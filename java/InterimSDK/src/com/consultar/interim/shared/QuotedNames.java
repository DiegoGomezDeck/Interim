package com.consultar.interim.shared;

import java.util.List;

public class QuotedNames {

   private static String separatorBefore(int index, int size) {
      if (index == 0) {
         return "";
      }
      return index == size - 1 ? " or " : ", ";
   }

   public static String listed(final List<String> names) {
      final int size   = SharedConversions.toInt(names.size());
      String    listed = "";
      for (int index = 0; index < size; index++) {
         listed += QuotedNames.separatorBefore(index, size) + "\"" + names.get(SharedConversions.toIndex(index)) + "\"";
      }
      return listed;
   }

   public void dispose() {
   }

}
