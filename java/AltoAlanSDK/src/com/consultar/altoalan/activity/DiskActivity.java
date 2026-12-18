package com.consultar.altoalan.activity;

public class DiskActivity {

   public static final int UNKNOWN = -1;

   private int _wordsRead;
   private int _wordsWritten;
   private int _cylinderChanges;
   private int _cylinder;
   private int _head;
   private int _sector;

   private void moveTo(int cylinder, int head, int sector) {
      if (_cylinder != DiskActivity.UNKNOWN && cylinder != _cylinder) {
         _cylinderChanges++;
      }
      _cylinder = cylinder;
      _head     = head;
      _sector   = sector;
   }

   public DiskActivity() {
      _wordsRead       = 0;
      _wordsWritten    = 0;
      _cylinderChanges = 0;
      _cylinder        = DiskActivity.UNKNOWN;
      _head            = DiskActivity.UNKNOWN;
      _sector          = DiskActivity.UNKNOWN;
   }

   public final int wordsRead() {
      return _wordsRead;
   }

   public final int wordsWritten() {
      return _wordsWritten;
   }

   public final int cylinderChanges() {
      return _cylinderChanges;
   }

   public final int cylinder() {
      return _cylinder;
   }

   public final int head() {
      return _head;
   }

   public final int sector() {
      return _sector;
   }

   public final void readWord(int cylinder, int head, int sector) {
      _wordsRead++;
      moveTo(cylinder, head, sector);
   }

   public final void wroteWord(int cylinder, int head, int sector) {
      _wordsWritten++;
      moveTo(cylinder, head, sector);
   }

   public final void clear() {
      _wordsRead       = 0;
      _wordsWritten    = 0;
      _cylinderChanges = 0;
   }

   public void dispose() {
   }

}
