package com.consultar.interim.host.activity;

import com.consultar.interim.activity.DiskActivity;

public class TridentLights {

   private final DiskActivity _activity;
   private boolean            _isLoaded;

   public TridentLights(DiskActivity activity) {
      _activity = activity;
      _isLoaded = false;
   }

   public final void load() {
      _isLoaded = true;
   }

   public final boolean isLoaded() {
      return _isLoaded;
   }

   public final boolean isReading() {
      return _activity.wordsRead() > 0 && !isWriting();
   }

   public final boolean isWriting() {
      return _activity.wordsWritten() > 0;
   }

   public void dispose() {
   }

}
