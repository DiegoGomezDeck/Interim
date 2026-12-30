package com.consultar.interim.javadesktop;

import javax.swing.*;
import com.consultar.interim.banner.*;
import com.consultar.interim.host.room.*;
import com.consultar.interim.shared.*;

public class Interim_JavaDesktop {

   private static final String HELP       = "/help";
   private static final String NOT_OPENED = "Not opened: ";

   private static String resources() {
      return System.getProperty("interim.resources", "resources");
   }

   public static OpenRoom_JavaDesktop open(final RunArgument_JavaDesktop argument) {
      final Room                     room     = argument.room();
      final RoomHelp_JavaDesktop     help     = new RoomHelp_JavaDesktop(new RunFolderFiles_JavaDesktop(resources() + HELP), argument);
      final RoomClock                clock    = new RoomClock(new SystemMillisClock_JavaDesktop());
      final AudioOutput_JavaDesktop  sound    = AudioOutputs_JavaDesktop.of(room, SourceDataLine_JavaDesktop::opened, System.err);
      final RoomAltos_JavaDesktop    altos    = new RoomAltos_JavaDesktop(argument, sound.sink(), clock, new ThreadFrameTimers_JavaDesktop());
      final RoomControls_JavaDesktop controls = new RoomControls_JavaDesktop(room, altos.commands(), altos.snapshots(), new SystemViewer_JavaDesktop());
      final RoomWindow_JavaDesktop   window   = new RoomWindow_JavaDesktop(room, altos.running(), altos.screens(), controls, new BackgroundPainter_JavaDesktop(room.background(), resources()), help);
      for (int machine = 0; machine < altos.size(); machine++) {
         altos.showIn(machine, window.viewOf(machine));
      }
      controls.showIn(window);
      return new OpenRoom_JavaDesktop(window, altos.running(), sound);
   }

   private static void openTheRoom(final String argument) {
      try {
         final RunArgument_JavaDesktop room = RunArgument_JavaDesktop.of(argument, resources());
         SwingUtilities.invokeLater(() -> open(room));
      }
      catch (final IllegalStateException refused) {
         System.err.println(NOT_OPENED + refused.getMessage());
         System.exit(1);
      }
   }

   private static void openTheLobby() {
      SwingUtilities.invokeLater(() -> new LobbyWindow_JavaDesktop(Lobby_JavaDesktop.in(resources()), (argument, lobby) -> open(RunArgument_JavaDesktop.of(argument, resources())).leadTo(lobby)));
   }

   public static void main(final String[] args) {
      if (args.length > 1) {
         System.err.println("Usage: ./run-java-desktop.sh [run name, room name, pack.dsk or file.snapshot]");
         System.exit(1);
      }
      System.out.println(AltoBanner.text());
      if (args.length == 0) {
         openTheLobby();
      }
      else {
         openTheRoom(args[0]);
      }
   }

}
