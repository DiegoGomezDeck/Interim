package com.consultar.interim.javadesktop;

import java.util.*;
import com.consultar.interim.host.panels.*;
import com.consultar.interim.host.room.*;
import com.consultar.interim.shared.*;

class DrawnRoom {

   static final String BARE   = "";
   static final String DOVER  = ", \"printer\": \"dover\"";
   static final String FULL   = DOVER + ", \"drive1\": \"blank\", \"trident0\": \"blank T-80\", \"playsAudioDAC\": true, \"utilityPort\": \"loudspeaker\"";
   static final int    WIDTH  = 1194;
   static final int    HEIGHT = 834;

   private static final PageSize ALTO = new PageSize(606, 808);

   private DrawnRoom() {
   }

   private static String machinesWith(final List<String> hardware) {
      final StringJoiner machines = new StringJoiner(", ", "{\"machines\": [", "]}");
      for (int machine = 0; machine < hardware.size(); machine++) {
         machines.add("{\"label\": \"Alto\", \"drive0\": null, \"hostAddress\": \"" + (machine + 1) + "\"" + hardware.get(machine) + "}");
      }
      return machines.toString();
   }

   static RoomStage of(final AltoPortrait portrait, final String... hardware) {
      final PageRect  page  = new PageRect(0, 0, WIDTH, HEIGHT);
      final RoomStage stage = new RoomStage(new NoFocus(), hardware.length, ALTO);
      stage.resize(page, page, 1);
      stage.wire(RoomWiring.of(RoomJSON.read("x.json", machinesWith(List.of(hardware)))));
      stage.showWiring(true);
      stage.drawAltosAs(portrait);
      return stage;
   }

   private static class NoFocus implements MachineFocus {

      @Override
      public void focus(final int machine) {
      }

      @Override
      public void overview() {
      }

      @Override
      public void dispose() {
      }

   }

}
