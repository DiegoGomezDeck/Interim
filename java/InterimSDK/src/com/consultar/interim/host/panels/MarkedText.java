package com.consultar.interim.host.panels;

import java.util.ArrayList;
import java.util.List;

public class MarkedText {

   private static final char BACKTICK = '`';

   public static List<MarkedRun> runsOf(final String text) {
      ArrayList<MarkedRun> runs   = new ArrayList<>();
      boolean              isCode = false;
      int                  start  = 0;
      while (start <= text.length()) {
         final int found    = text.indexOf(MarkedText.BACKTICK, start);
         final int backtick = found == -1 ? text.length() : found;
         if (backtick > start) {
            runs.add(new MarkedRun(text.substring(start, start + (backtick - start)), isCode));
         }
         isCode = !isCode;
         start  = backtick + 1;
      }
      return runs;
   }

   public void dispose() {
   }

}
