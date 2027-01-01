package com.consultar.interim.shared;

public class SetupJSON {

   private static final String NONE      = "";
   private static final String SETUP     = "setup";
   private static final String SEPARATOR = ", ";

   private static String wordIn(final FlatJSONObject object, final SetupSetting setting) {
      if (setting.isSwitch()) {
         return object.isBoolean(setting.name()) ? object.said(setting.name()) : SetupJSON.NONE;
      }
      return object.textOr(setting.name(), SetupJSON.NONE);
   }

   private static String member(final SetupSetting setting, final String word) {
      return SetupJSON.quoted(setting.name()) + ": " + (setting.isSwitch() ? word : SetupJSON.quoted(word));
   }

   private static String quoted(final String text) {
      return "\"" + text + "\"";
   }

   public static SetupValues read(final FlatJSONObject object) {
      SetupValues values = new SetupValues();
      for (final SetupSetting setting : SetupSetting.all()) {
         final String word = SetupJSON.wordIn(object, setting);
         if (setting.accepts(word)) {
            values = values.with(setting.name(), word);
         }
      }
      return values;
   }

   public static SetupValues readText(final String text) {
      try {
         return SetupJSON.read(new FlatJSONObject(text));
      }
      catch (final IllegalArgumentException unreadable) {
         return new SetupValues();
      }
   }

   public static SetupValues proposedIn(final FlatJSONObject room) {
      return room.isObject(SetupJSON.SETUP) ? SetupJSON.read(room.object(SetupJSON.SETUP)) : new SetupValues();
   }

   public static String textOf(final SetupValues values) {
      String members = "";
      for (final SetupSetting setting : SetupSetting.all()) {
         if (values.has(setting.name())) {
            members += (members.isEmpty() ? SetupJSON.NONE : SetupJSON.SEPARATOR) + SetupJSON.member(setting, values.word(setting.name()));
         }
      }
      return "{" + members + "}";
   }

   public static String putIn(final String json, final SetupValues values) {
      return new FlatJSONObject(json).with(SetupJSON.SETUP, SetupJSON.textOf(values));
   }

   public void dispose() {
   }

}
