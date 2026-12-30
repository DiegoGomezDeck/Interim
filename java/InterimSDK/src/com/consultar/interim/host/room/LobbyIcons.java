package com.consultar.interim.host.room;

import com.consultar.interim.shared.NamedSnapshot;
import com.consultar.interim.shared.Room;
import com.consultar.interim.shared.RunTopic;
import java.util.ArrayList;
import java.util.List;

public class LobbyIcons {

   private static boolean hasPrinter(final Room room) {
      for (int machine = 0; machine < room.size(); machine++) {
         if (room.machine(machine).run().prints()) {
            return true;
         }
      }
      return false;
   }

   public static List<LobbyIcon> of(final Room room, final List<NamedSnapshot> ready) {
      ArrayList<LobbyIcon> icons = new ArrayList<>();
      if (!ready.isEmpty()) {
         icons.add(LobbyIcon.ready());
      }
      for (final RunTopic topic : RunTopic.all()) {
         if (room.isAbout(topic.name())) {
            icons.add(LobbyIcon.of(topic));
         }
      }
      if (room.hasSound()) {
         icons.add(LobbyIcon.sound());
      }
      if (LobbyIcons.hasPrinter(room)) {
         icons.add(LobbyIcon.printer());
      }
      return icons;
   }

   public void dispose() {
   }

}
