package com.consultar.altoalan.filesystem;

import com.consultar.altoalan.words.Word16Field;

public class DiskAddress {

   private static final int         HEADS          = 2;
   private static final int         TRACK_SECTORS  = 12;
   public static final int          CYLINDER_PAGES = DiskAddress.HEADS * DiskAddress.TRACK_SECTORS;
   private static final Word16Field SECTOR         = new Word16Field(12, 4);
   private static final Word16Field CYLINDER       = new Word16Field(3, 9);
   private static final Word16Field HEAD           = new Word16Field(2, 1);

   private int _cylinder;
   private int _head;
   private int _sector;

   public DiskAddress(int cylinder, int head, int sector) {
      _cylinder = cylinder;
      _head     = head;
      _sector   = sector;
   }

   public static DiskAddress fromRDA(short rda) {
      return new DiskAddress(DiskAddress.CYLINDER.extractFrom(rda), DiskAddress.HEAD.extractFrom(rda), DiskAddress.SECTOR.extractFrom(rda));
   }

   public static DiskAddress fromVDA(int vda) {
      final int track = vda / DiskAddress.TRACK_SECTORS;
      return new DiskAddress(track / DiskAddress.HEADS, track % DiskAddress.HEADS, vda % DiskAddress.TRACK_SECTORS);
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

   public final int vda() {
      return (_cylinder * DiskAddress.HEADS + _head) * DiskAddress.TRACK_SECTORS + _sector;
   }

   public void dispose() {
   }

}
