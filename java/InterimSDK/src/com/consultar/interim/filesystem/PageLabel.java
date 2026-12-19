package com.consultar.interim.filesystem;

import com.consultar.interim.disk.DiskAddress;
import com.consultar.interim.disk.DiskPack;
import com.consultar.interim.disk.DiskRecord;

public class PageLabel {

   private static final int NEXT_RDA = 0;
   private static final int NBYTES   = 3;

   private final short _nextRDA;
   private final int   _nbytes;

   private static short wordOf(DiskPack pack, final DiskAddress address, int word) {
      return pack.read(address.cylinder(), address.head(), address.sector(), DiskRecord.LABEL, word);
   }

   public PageLabel(DiskPack pack, final DiskAddress address) {
      _nextRDA = PageLabel.wordOf(pack, address, PageLabel.NEXT_RDA);
      _nbytes  = PageLabel.wordOf(pack, address, PageLabel.NBYTES) & 0xFFFF;
   }

   public final boolean isLast() {
      return (_nextRDA & 0xFFFF) == 0;
   }

   public final DiskAddress next() {
      return DiskAddress.fromRDA(_nextRDA);
   }

   public final int nbytes() {
      return _nbytes;
   }

   public void dispose() {
   }

}
