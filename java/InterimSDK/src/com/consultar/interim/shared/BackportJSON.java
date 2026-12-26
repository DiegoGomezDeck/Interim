package com.consultar.interim.shared;

import java.util.Objects;

public class BackportJSON {

   private static final String BACKPORT      = "backport";
   private static final String FULL          = "full";
   private static final String PARTIAL       = "partial";
   private static final String NO_LABEL      = "";
   private static final String FULL_LABEL    = "Backport";
   private static final String PARTIAL_LABEL = "Partial backport";

   private static String quoted(final String text) {
      return "\"" + text + "\"";
   }

   public static String readLabel(final String owner, final FlatJSONObject object) {
      if (!object.has(BackportJSON.BACKPORT)) {
         return BackportJSON.NO_LABEL;
      }
      final String said = object.said(BackportJSON.BACKPORT);
      if (!Objects.equals(said, BackportJSON.quoted(BackportJSON.FULL)) && !Objects.equals(said, BackportJSON.quoted(BackportJSON.PARTIAL))) {
         throw new IllegalArgumentException(owner + " says " + BackportJSON.BACKPORT + " " + said + ": it is "
               + BackportJSON.quoted(BackportJSON.FULL) + " or " + BackportJSON.quoted(BackportJSON.PARTIAL));
      }
      return Objects.equals(said, BackportJSON.quoted(BackportJSON.FULL)) ? BackportJSON.FULL_LABEL : BackportJSON.PARTIAL_LABEL;
   }

   public void dispose() {
   }

}
