package com.consultar.interim.filesystem;

import com.consultar.interim.disk.DiskAddress;
import com.consultar.interim.disk.DiskPack;
import com.consultar.interim.disk.DiskRecord;

public class FileWords {

   private DiskPack  _pack;
   private FilePages _pages;
   private int       _pageVDA;
   private int       _pageWords;
   private int       _word;

   private DiskAddress page() {
      return DiskAddress.fromVDA(_pageVDA);
   }

   private void skipReadPages() {
      while (_word >= _pageWords && _pages.hasNext()) {
         _pageVDA   = _pages.next().vda();
         _pageWords = (new PageLabel(_pack, page()).nbytes() + 1) / 2;
         _word      = 0;
      }
   }

   public FileWords(DiskPack pack, final DiskAddress leader) {
      _pack      = pack;
      _pages     = new FilePages(pack, leader);
      _pageVDA   = leader.vda();
      _pageWords = 0;
      _word      = 0;
      skipReadPages();
   }

   public final boolean hasNext() {
      return _word < _pageWords;
   }

   public final short next() {
      final DiskAddress address = page();
      final short       word    = _pack.read(address.cylinder(), address.head(), address.sector(), DiskRecord.DATA, _word);
      _word++;
      skipReadPages();
      return word;
   }

   public void dispose() {
   }

}
