package com.consultar.interim.host.room;

import com.consultar.interim.shared.RunTopic;

public class LobbyIcon {

   private String _name;
   private String _title;

   private LobbyIcon(final String name, final String title) {
      _name  = name;
      _title = title;
   }

   public static LobbyIcon highlights() {
      return new LobbyIcon("highlights", "Highlights");
   }

   public static LobbyIcon all() {
      return new LobbyIcon("all", "All");
   }

   public static LobbyIcon ready() {
      return new LobbyIcon("ready", "Ready to use");
   }

   public static LobbyIcon encyclopedia() {
      return new LobbyIcon("encyclopedia", "Encyclopedia");
   }

   public static LobbyIcon of(final RunTopic topic) {
      return new LobbyIcon(topic.name(), topic.title());
   }

   public static LobbyIcon sound() {
      return new LobbyIcon("sound", "Sound");
   }

   public static LobbyIcon printer() {
      return new LobbyIcon("printer", "Printer");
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
