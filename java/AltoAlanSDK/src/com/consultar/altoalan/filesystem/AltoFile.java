package com.consultar.altoalan.filesystem;

import com.consultar.altoalan.disk.DiskPack;

public class AltoFile {

   private static final int PAGE_BYTES = 512;

   private DiskPack          _pack;
   private final DiskAddress _leader;

   private void BABEL_CANT_CONVERT_3() {
      BABEL_CANT_CONVERT("AltoFile.hpp:17: A copy of DiskAddress with its implicit copy constructor (Java has none): use a const DiskAddress&, or write the copy constructor");
   }

   public final DiskAddress leader() {
      BABEL_CANT_CONVERT("AltoFile.cpp:14: A copy of DiskAddress with its implicit copy constructor (Java has none): use a const DiskAddress&, or write the copy constructor");
   }

   public final LeaderPage leaderPage() {
      return new LeaderPage(_pack, _leader);
   }

   public final int length() {
      int       length = 0;
      FilePages pages  = new FilePages(_pack, _leader);
      while (pages.hasNext()) {
         final PageLabel label = new PageLabel(_pack, pages.next());
         length += label.isLast() ? label.nbytes() : AltoFile.PAGE_BYTES;
      }
      return length;
   }

   public void dispose() {
   }

}
