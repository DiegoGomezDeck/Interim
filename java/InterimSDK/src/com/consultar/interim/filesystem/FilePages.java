package com.consultar.interim.filesystem;

import com.consultar.interim.disk.DiskAddress;
import com.consultar.interim.disk.DiskPack;

public class FilePages {

   private DiskPack _pack;
   private int      _currentVDA;
   private boolean  _hasNext;
   private int      _pagesLeft;

   private DiskAddress current() {
      return DiskAddress.fromVDA(_currentVDA);
   }

   public FilePages(DiskPack pack, final DiskAddress leader) {
      _pack       = pack;
      _currentVDA = leader.vda();
      _hasNext    = !new PageLabel(pack, leader).isLast();
      _pagesLeft  = pack.cylinders() * DiskAddress.CYLINDER_PAGES;
   }

   public final boolean hasNext() {
      return _hasNext && _pagesLeft > 0;
   }

   public final DiskAddress next() {
      _currentVDA = new PageLabel(_pack, current()).next().vda();
      _hasNext    = !new PageLabel(_pack, current()).isLast();
      _pagesLeft--;
      return current();
   }

   public void dispose() {
   }

}
