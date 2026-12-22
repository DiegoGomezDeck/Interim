package com.consultar.interim.shared;

import java.util.Objects;

public class BackgroundJSON {

   private static final String COLOR      = "backgroundColor";
   private static final String IMAGE      = "backgroundImage";
   private static final String FIT        = "backgroundFit";
   private static final String CREDIT     = "backgroundCredit";
   private static final String OURS       = "backgrounds/";
   private static final String RESTRICTED = "restricted/";
   private static final String PARENT     = "..";

   private static String color(final String owner, final FlatJSONObject object) {
      if (!object.has(BackgroundJSON.COLOR)) {
         return BackgroundColor.BLACK;
      }
      if (!object.hasText(BackgroundJSON.COLOR) || !BackgroundColor.isBackgroundColor(object.text(BackgroundJSON.COLOR))) {
         throw new IllegalArgumentException(
               owner + " says " + BackgroundJSON.COLOR + " " + BackgroundColor.complaintAbout(object.said(BackgroundJSON.COLOR)));
      }
      return object.text(BackgroundJSON.COLOR);
   }

   private static String image(final String owner, final FlatJSONObject object) {
      if (!object.has(BackgroundJSON.IMAGE)) {
         return "";
      }
      if (!object.hasText(BackgroundJSON.IMAGE) || !BackgroundJSON.isImage(object.text(BackgroundJSON.IMAGE))) {
         throw new IllegalArgumentException(owner + " says " + BackgroundJSON.IMAGE + " " + object.said(BackgroundJSON.IMAGE)
               + ": it is the path of an image in " + BackgroundJSON.OURS + " or in " + BackgroundJSON.RESTRICTED);
      }
      return object.text(BackgroundJSON.IMAGE);
   }

   private static String fit(final String owner, final FlatJSONObject object) {
      if (!object.has(BackgroundJSON.FIT)) {
         return Background.FILL;
      }
      if (!object.hasText(BackgroundJSON.FIT) || !BackgroundJSON.isFit(object.text(BackgroundJSON.FIT))) {
         throw new IllegalArgumentException(owner + " says " + BackgroundJSON.FIT + " " + object.said(BackgroundJSON.FIT) + ": it is \""
               + Background.FILL + "\", \"" + Background.FIT + "\" or \"" + Background.TILE + "\"");
      }
      return object.text(BackgroundJSON.FIT);
   }

   private static String credit(final String owner, final FlatJSONObject object) {
      if (!object.has(BackgroundJSON.CREDIT)) {
         return "";
      }
      if (!object.hasText(BackgroundJSON.CREDIT)) {
         throw new IllegalArgumentException(
               owner + " says " + BackgroundJSON.CREDIT + " " + object.said(BackgroundJSON.CREDIT) + ": it is a text, whose the image is");
      }
      return object.text(BackgroundJSON.CREDIT);
   }

   private static boolean isImage(final String path) {
      return (BackgroundJSON.isIn(BackgroundJSON.OURS, path) || BackgroundJSON.isIn(BackgroundJSON.RESTRICTED, path))
            && path.indexOf(BackgroundJSON.PARENT) == -1;
   }

   private static boolean isIn(final String folder, final String path) {
      return path.length() > folder.length() && Objects.equals(path.substring(0, 0 + folder.length()), folder);
   }

   private static boolean isFit(final String text) {
      return Objects.equals(text, Background.FILL) || Objects.equals(text, Background.FIT) || Objects.equals(text, Background.TILE);
   }

   public static Background read(final String owner, final FlatJSONObject object) {
      return new Background(BackgroundJSON.color(owner, object), BackgroundJSON.image(owner, object), BackgroundJSON.fit(owner, object),
            BackgroundJSON.credit(owner, object));
   }

   public void dispose() {
   }

}
