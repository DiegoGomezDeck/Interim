package com.consultar.interim.host.activity;

import com.consultar.interim.activity.DiskActivity;
import com.consultar.interim.activity.TaskActivity;
import com.consultar.interim.microcode.Task;

public class DiabloLights {

   private final DiskActivity _activity;
   private final TaskActivity _tasks;
   private boolean            _isLoaded;

   public DiabloLights(DiskActivity activity, TaskActivity tasks) {
      _activity = activity;
      _tasks    = tasks;
      _isLoaded = false;
   }

   public final void load() {
      _isLoaded = true;
   }

   public final boolean isLoaded() {
      return _isLoaded;
   }

   public final boolean isReading() {
      return _activity.wordsRead() > 0 && _tasks.cycles(Task.KWD) > 0 && !isWriting();
   }

   public final boolean isWriting() {
      return _activity.wordsWritten() > 0;
   }

   public final boolean isSeeking() {
      return _activity.cylinderChanges() > 0;
   }

   public final int cylinder() {
      return _activity.cylinder();
   }

   public final int head() {
      return _activity.head();
   }

   public final int sector() {
      return _activity.sector();
   }

   public void dispose() {
   }

}
