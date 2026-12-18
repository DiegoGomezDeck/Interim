package com.consultar.altoalan.filesystem;

import com.consultar.altoalan.disk.DiskPack;

public class AltoFile {

   private static final int PAGE_BYTES = 512;

   private DiskPack  _pack;
   private final int _leaderVDA;

   public AltoFile(DiskPack pack, final DiskAddress leader) {
      _pack      = pack;
      _leaderVDA = leader.vda();
   }

   public final DiskAddress leader() {
      return DiskAddress.fromVDA(_leaderVDA);
   }

   public final LeaderPage leaderPage() {
      return new LeaderPage(_pack, leader());
   }

   public final int length() {
      int       length = 0;
      FilePages pages  = new FilePages(_pack, leader());
      while (pages.hasNext()) {
         final PageLabel label = new PageLabel(_pack, pages.next());
         length += label.isLast() ? label.nbytes() : AltoFile.PAGE_BYTES;
      }
      return length;
   }

   public void dispose() {
   }

}
