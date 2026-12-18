package com.consultar.altoalan.filesystem;

import com.consultar.altoalan.disk.DiskPack;
import com.consultar.altoalan.disk.DiskRecord;

public class FileWords {

   private DiskPack    _pack;
   private FilePages   _pages;
   private DiskAddress _page;
   private int         _pageWords;
   private int         _word;

   private void skipReadPages() {
      while (_word >= _pageWords && _pages.hasNext()) {
         BABEL_CANT_CONVERT("FileWords.cpp:19: Unsupported name \"operator=\" (not a Java identifier) in: operator=");
         _pageWords = (new PageLabel(_pack, _page).nbytes() + 1) / 2;
         _word      = 0;
      }
   }

   private void BABEL_CANT_CONVERT_6() {
      BABEL_CANT_CONVERT("FileWords.hpp:20: A copy of DiskAddress with its implicit copy constructor (Java has none): use a const DiskAddress&, or write the copy constructor");
   }

   public final boolean hasNext() {
      return _word < _pageWords;
   }

   public final short next() {
      final short word = _pack.read(_page.cylinder(), _page.head(), _page.sector(), DiskRecord.DATA, _word);
      _word++;
      skipReadPages();
      return word;
   }

   public void dispose() {
   }

}
