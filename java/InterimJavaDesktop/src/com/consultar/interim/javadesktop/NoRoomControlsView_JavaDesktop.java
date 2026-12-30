package com.consultar.interim.javadesktop;

import java.nio.file.*;
import java.util.function.*;
import com.consultar.interim.platform.snapshots.*;

public class NoRoomControlsView_JavaDesktop implements RoomControlsView_JavaDesktop {

   @Override
   public void showPaused(final boolean isPaused) {
   }

   @Override
   public void ask(final String question, final String warning, final String confirmation, final Runnable confirmed) {
   }

   @Override
   public void tellWhereTheSheetsAre(final Path pdf) {
   }

   @Override
   public void tell(final String title, final String reason) {
   }

   @Override
   public void askWhereToSave(final String proposal, final BiConsumer<String, SnapshotContents> save) {
   }

}
