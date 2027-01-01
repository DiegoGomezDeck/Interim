package com.consultar.interim.shared;

import java.util.Map;
import java.util.Objects;
import java.util.TreeMap;

public class SetupValues {

   private TreeMap<String, String> _words;

   private SetupValues(final Map<String, String> words) {
      _words = new TreeMap<>(words);
   }

   public SetupValues() {
      _words = new TreeMap<>();
   }

   public static SetupValues ofInterim() {
      TreeMap<String, String> words = new TreeMap<>();
      for (final SetupSetting setting : SetupSetting.all()) {
         words.put(setting.name(), setting.standard());
      }
      return new SetupValues(words);
   }

   public final boolean isEmpty() {
      return _words.isEmpty();
   }

   public final boolean has(final String setting) {
      return _words.containsKey(setting);
   }

   public final String word(final String setting) {
      return _words.get(setting);
   }

   public final boolean isOn(final String setting) {
      return Objects.equals(word(setting), SetupSetting.ON);
   }

   public final SetupValues with(final String setting, final String word) {
      TreeMap<String, String> words = new TreeMap<>();
      words.put(setting, word);
      return new SetupValues(words).over(this);
   }

   public final SetupValues withSwitch(final String setting, boolean on) {
      return with(setting, on ? SetupSetting.ON : SetupSetting.OFF);
   }

   public final SetupValues without(final String setting) {
      TreeMap<String, String> words = new TreeMap<>(_words);
      words.remove(setting);
      return new SetupValues(words);
   }

   public final SetupValues over(final SetupValues under) {
      TreeMap<String, String> words = new TreeMap<>();
      for (final SetupSetting setting : SetupSetting.all()) {
         final String name = setting.name();
         if (has(name)) {
            words.put(name, word(name));
         }
         else if (under.has(name)) {
            words.put(name, under.word(name));
         }
      }
      return new SetupValues(words);
   }

   public final boolean areThoseOf(final SetupValues that) {
      for (final SetupSetting setting : SetupSetting.all()) {
         final String name = setting.name();
         if (has(name) != that.has(name) || (has(name) && !Objects.equals(word(name), that.word(name)))) {
            return false;
         }
      }
      return true;
   }

   public void dispose() {
   }

}
