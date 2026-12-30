package com.consultar.interim.javadesktop;

import java.nio.file.*;
import java.util.*;
import java.util.function.*;
import com.consultar.interim.platform.snapshots.*;

class RoomControlsViewSpy implements RoomControlsView_JavaDesktop {

   final List<Boolean> paused    = new ArrayList<>();
   final List<String>  questions = new ArrayList<>();
   final List<Path>    unopened  = new ArrayList<>();
   final List<String>  told      = new ArrayList<>();
   final List<String>  proposals = new ArrayList<>();

   private Runnable                             _confirmed = () -> {
   };
   private BiConsumer<String, SnapshotContents> _save      = (path, contents) -> {
   };

   void save(final String path, final SnapshotContents contents) {
      _save.accept(path, contents);
   }

   void confirm() {
      _confirmed.run();
   }

   @Override
   public void showPaused(final boolean isPaused) {
      paused.add(isPaused);
   }

   @Override
   public void ask(final String question, final String warning, final String confirmation, final Runnable confirmed) {
      questions.add(question + " / " + warning + " / " + confirmation);
      _confirmed = confirmed;
   }

   @Override
   public void tellWhereTheSheetsAre(final Path pdf) {
      unopened.add(pdf);
   }

   @Override
   public void tell(final String title, final String reason) {
      told.add(title + ": " + reason);
   }

   @Override
   public void askWhereToSave(final String proposal, final BiConsumer<String, SnapshotContents> save) {
      proposals.add(proposal);
      _save = save;
   }

}
