package com.consultar.interim.javadesktop;

import javax.swing.*;
import com.consultar.interim.host.room.*;

public class OpenRoom_JavaDesktop {

   private static final int FRAME_MILLISECONDS = 16;

   private final RoomWindow_JavaDesktop  _window;
   private final RunningRoom             _room;
   private final AudioOutput_JavaDesktop _sound;
   private final Timer                   _frames;

   public OpenRoom_JavaDesktop(final RoomWindow_JavaDesktop window, final RunningRoom room, final AudioOutput_JavaDesktop sound) {
      _window = window;
      _room   = room;
      _sound  = sound;
      _frames = new Timer(FRAME_MILLISECONDS, event -> room.step());
      _frames.start();
   }

   private void switchOff() {
      _frames.stop();
      _room.switchOff();
      _sound.close();
   }

   public void leadTo(final Runnable lobby) {
      _window.offerTheLobby(() -> {
         switchOff();
         lobby.run();
         _window.close();
      });
   }

}
