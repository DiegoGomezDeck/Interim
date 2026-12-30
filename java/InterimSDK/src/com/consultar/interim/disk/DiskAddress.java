package com.consultar.interim.disk;

import com.consultar.interim.words.Word16Field;

public class DiskAddress {

   public static final int          HEADS          = 2;
   public static final int          TRACK_SECTORS  = 12;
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
      return new DiskAddress(DiskAddress.cylinderOf(rda), DiskAddress.headOf(rda), DiskAddress.SECTOR.extractFrom(rda));
   }

   public static DiskAddress fromVDA(int vda) {
      final int track = vda / DiskAddress.TRACK_SECTORS;
      return new DiskAddress(track / DiskAddress.HEADS, track % DiskAddress.HEADS, vda % DiskAddress.TRACK_SECTORS);
   }

   public static int cylinderOf(short rda) {
      return DiskAddress.CYLINDER.extractFrom(rda);
   }

   public static int headOf(short rda) {
      return DiskAddress.HEAD.extractFrom(rda);
   }

   public static int vdaOf(int cylinder, int head, int sector) {
      return (cylinder * DiskAddress.HEADS + head) * DiskAddress.TRACK_SECTORS + sector;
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
      return DiskAddress.vdaOf(_cylinder, _head, _sector);
   }

   public void dispose() {
   }

}
