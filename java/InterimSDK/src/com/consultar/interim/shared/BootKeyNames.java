package com.consultar.interim.shared;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Objects;

public class BootKeyNames {

   public static final int NOT_NAMED = -1;

   public static List<String> all() {
      return new ArrayList<>(Arrays.asList("DIGIT_5", "DIGIT_4", "DIGIT_6", "E", "DIGIT_7", "D", "U", "V", "DIGIT_0", "K", "MINUS", "P", "SLASH",
                                           "BACKSLASH", "LF", "BS", "DIGIT_3", "DIGIT_2", "W", "Q", "S", "A", "DIGIT_9", "I", "X", "O", "L", "COMMA",
                                           "QUOTE", "RIGHT_BRACKET", "BLANK_MIDDLE", "BLANK_TOP"));
   }

   public static int indexOf(final String name) {
      final List<String> names = BootKeyNames.all();
      for (int index = 0; index < SharedConversions.toInt(names.size()); index++) {
         if (Objects.equals(names.get(SharedConversions.toIndex(index)), name)) {
            return index;
         }
      }
      return BootKeyNames.NOT_NAMED;
   }

   public static boolean isNamed(final String name) {
      return BootKeyNames.indexOf(name) != BootKeyNames.NOT_NAMED;
   }

   public void dispose() {
   }

}
