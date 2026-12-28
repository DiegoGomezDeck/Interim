package com.consultar.interim.shared;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

public class RunTopic {

   private String _name;
   private String _title;

   private static String separatorBefore(int index, int size) {
      if (index == 0) {
         return "";
      }
      return index == size - 1 ? " or " : ", ";
   }

   public RunTopic(final String name, final String title) {
      _name  = name;
      _title = title;
   }

   public static List<RunTopic> all() {
      ArrayList<RunTopic> topics = new ArrayList<>();
      topics.add(new RunTopic("smalltalk", "Smalltalk"));
      topics.add(new RunTopic("games", "Games"));
      topics.add(new RunTopic("demos", "Demos"));
      topics.add(new RunTopic("office", "Office"));
      topics.add(new RunTopic("network", "Network"));
      topics.add(new RunTopic("programming", "Programming"));
      topics.add(new RunTopic("chips", "Chips"));
      topics.add(new RunTopic("tests", "Tests"));
      topics.add(new RunTopic("system", "System"));
      return topics;
   }

   public static boolean isNamed(final String name) {
      final List<RunTopic> topics = RunTopic.all();
      for (int index = 0; index < SharedConversions.toInt(topics.size()); index++) {
         if (Objects.equals(topics.get(SharedConversions.toIndex(index)).name(), name)) {
            return true;
         }
      }
      return false;
   }

   public static String namesQuoted() {
      final List<RunTopic> topics = RunTopic.all();
      final int            size   = SharedConversions.toInt(topics.size());
      String               names  = "";
      for (int index = 0; index < size; index++) {
         names += RunTopic.separatorBefore(index, size) + "\"" + topics.get(SharedConversions.toIndex(index)).name() + "\"";
      }
      return names;
   }

   public final String name() {
      return _name;
   }

   public final String title() {
      return _title;
   }

   public void dispose() {
   }

}
