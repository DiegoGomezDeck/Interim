package com.consultar.interim.shared;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

public class RunTopic {

   private String _name;
   private String _title;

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
      topics.add(new RunTopic("modern", "Modern"));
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
      ArrayList<String>    names  = new ArrayList<>();
      for (int index = 0; index < SharedConversions.toInt(topics.size()); index++) {
         names.add(topics.get(SharedConversions.toIndex(index)).name());
      }
      return QuotedNames.listed(names);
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
