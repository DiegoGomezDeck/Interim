package com.consultar.interim.javadesktop;

import java.nio.file.*;
import java.util.function.*;
import com.consultar.interim.platform.snapshots.*;

public interface RoomControlsView_JavaDesktop {

   void showPaused(boolean isPaused);

   void ask(String question, String warning, String confirmation, Runnable confirmed);

   void tellWhereTheSheetsAre(Path pdf);

   void tell(String title, String reason);

   void askWhereToSave(String proposal, BiConsumer<String, SnapshotContents> save);

}
