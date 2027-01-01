package com.consultar.interim.shared;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Objects;

public class SetupSetting {

   private static final int NOT_A_WORD = -1;

   private String            _name;
   private ArrayList<String> _words;
   private String            _standard;

   private SetupSetting(final String name, final List<String> words, final String standard) {
      _name     = name;
      _words    = new ArrayList<>(words);
      _standard = standard;
   }

   private static SetupSetting switchNamed(final String name) {
      return new SetupSetting(name, new ArrayList<>(Arrays.asList(SetupSetting.OFF, SetupSetting.ON)), SetupSetting.ON);
   }

   public static final String ON                = "true";
   public static final String OFF               = "false";
   public static final String TITLE_BARS        = "titleBars";
   public static final String CABLE_AND_DEVICES = "cableAndDevices";
   public static final String HARDWARE_SOUND    = "hardwareSound";
   public static final String FANS_AND_MOTORS   = "fansAndMotors";
   public static final String ROOM_BUTTON       = "roomButton";
   public static final String ALTOS             = "altos";
   public static final String BACKGROUND        = "background";
   public static final String BORDER            = "border";

   public static List<SetupSetting> all() {
      ArrayList<SetupSetting> settings = new ArrayList<>();
      settings.add(SetupSetting.switchNamed(SetupSetting.TITLE_BARS));
      settings.add(SetupSetting.switchNamed(SetupSetting.CABLE_AND_DEVICES));
      settings.add(SetupSetting.switchNamed(SetupSetting.HARDWARE_SOUND));
      settings.add(SetupSetting.switchNamed(SetupSetting.FANS_AND_MOTORS));
      settings.add(SetupSetting.switchNamed(SetupSetting.ROOM_BUTTON));
      settings.add(new SetupSetting(SetupSetting.ALTOS, new ArrayList<>(Arrays.asList("screen", "keyboard", "whole")), "screen"));
      settings.add(new SetupSetting(SetupSetting.BACKGROUND, new ArrayList<>(Arrays.asList("room", "black", "gray", "white", "beige", "dither")),
            "room"));
      settings.add(new SetupSetting(SetupSetting.BORDER, new ArrayList<>(Arrays.asList("none", "black", "white")), "black"));
      return settings;
   }

   public static SetupSetting named(final String name) {
      for (final SetupSetting setting : SetupSetting.all()) {
         if (Objects.equals(setting.name(), name)) {
            return setting;
         }
      }
      throw new IllegalArgumentException("Setup has no " + name);
   }

   public final String name() {
      return _name;
   }

   public final List<String> words() {
      return _words;
   }

   public final String standard() {
      return _standard;
   }

   public final boolean isSwitch() {
      return Objects.equals(_words.get(_words.size() - 1), SetupSetting.ON);
   }

   public final int indexOf(final String word) {
      for (int index = 0; index < SharedConversions.toInt(_words.size()); index++) {
         if (Objects.equals(_words.get(SharedConversions.toIndex(index)), word)) {
            return index;
         }
      }
      return SetupSetting.NOT_A_WORD;
   }

   public final boolean accepts(final String word) {
      return indexOf(word) != SetupSetting.NOT_A_WORD;
   }

   public void dispose() {
   }

}
