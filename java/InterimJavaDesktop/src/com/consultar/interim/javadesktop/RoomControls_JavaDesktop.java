package com.consultar.interim.javadesktop;

import java.nio.file.*;
import java.util.*;
import com.consultar.interim.dover.*;
import com.consultar.interim.host.panels.*;
import com.consultar.interim.platform.snapshots.*;
import com.consultar.interim.shared.*;

public class RoomControls_JavaDesktop {

   private static final String NOT_SAVED = "Not saved";

   private final Room                         _room;
   private final RoomCommands_JavaDesktop     _commands;
   private final SnapshotCommands_JavaDesktop _snapshots;
   private final DocumentViewer_JavaDesktop   _viewer;
   private RoomControlsView_JavaDesktop       _view = new NoRoomControlsView_JavaDesktop();

   public RoomControls_JavaDesktop(final Room room, final RoomCommands_JavaDesktop commands, final SnapshotCommands_JavaDesktop snapshots, final DocumentViewer_JavaDesktop viewer) {
      _room      = room;
      _commands  = commands;
      _snapshots = snapshots;
      _viewer    = viewer;
   }

   public void showIn(final RoomControlsView_JavaDesktop view) {
      _view = view;
      _view.showPaused(_commands.isPaused());
   }

   public void pauseOrResume() {
      if (_commands.isPaused()) {
         _commands.resume();
      }
      else {
         _commands.pause();
      }
      _view.showPaused(_commands.isPaused());
   }

   public void askForPower(final boolean on, final int machine) {
      if (on) {
         _commands.powerOn(machine);
         return;
      }
      final String alto = _room.machine(machine).label();
      _view.ask(PowerOffQuestion.question(alto), PowerOffQuestion.warning(), PowerOffQuestion.confirmation(), () -> _commands.powerOff(machine));
   }

   public void askForTheLobby(final Runnable leave) {
      _view.ask(BackToLobby.question(), BackToLobby.warning(_room.size()), BackToLobby.confirmation(), leave);
   }

   public boolean prints(final int machine) {
      return _room.machine(machine).run().prints();
   }

   public boolean anyAltoPrints() {
      for (int machine = 0; machine < _room.size(); machine++) {
         if (prints(machine)) {
            return true;
         }
      }
      return false;
   }

   public List<PrintedPage> sheetsOf(final int machine) {
      return _commands.printedSheets(machine);
   }

   public void openSheets(final int machine) {
      final Path pdf = SheetsFile_JavaDesktop.of(_room.machine(machine).run(), sheetsOf(machine));
      if (!_viewer.opens(pdf)) {
         _view.tellWhereTheSheetsAre(pdf);
      }
   }

   public void askToSaveASnapshot() {
      final RoomSnapshot whole;
      try {
         whole = _snapshots.take();
      }
      catch (final IllegalStateException refused) {
         _view.tell(NOT_SAVED, refused.getMessage());
         return;
      }
      _view.askWhereToSave(_snapshots.proposal(), (path, contents) -> save(whole, contents, path));
   }

   private void save(final RoomSnapshot whole, final SnapshotContents contents, final String path) {
      try {
         _snapshots.save(whole, contents, path);
      }
      catch (final IllegalStateException refused) {
         _view.tell(NOT_SAVED, refused.getMessage());
      }
   }

}
