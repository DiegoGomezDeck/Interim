package com.consultar.interim.host.panels;

import com.consultar.interim.input.AltoKey;

public class AltoKeyCap {

   public AltoKey key;
   public String  label;
   public int     row;
   public double  column;
   public double  width;

   public AltoKeyCap(AltoKey itsKey, final String itsLabel, int itsRow, double itsColumn, double itsWidth) {
      key    = itsKey;
      label  = itsLabel;
      row    = itsRow;
      column = itsColumn;
      width  = itsWidth;
   }

   public final boolean isSpecial() {
      for (final AltoKey special : GlobalMembersAltoKeyCap.SPECIAL_KEYS) {
         if (special == key) {
            return true;
         }
      }
      return false;
   }

   public void dispose() {
   }

}
