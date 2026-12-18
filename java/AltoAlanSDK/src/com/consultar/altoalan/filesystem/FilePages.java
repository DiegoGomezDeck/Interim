package com.consultar.altoalan.filesystem;

import com.consultar.altoalan.disk.DiskPack;

public class FilePages {

   private DiskPack    _pack;
   private DiskAddress _current;
   private boolean     _hasNext;
   private int         _pagesLeft;

   private void BABEL_CANT_CONVERT_4() {
      BABEL_CANT_CONVERT("FilePages.hpp:16: A copy of DiskAddress with its implicit copy constructor (Java has none): use a const DiskAddress&, or write the copy constructor");
   }

   public final boolean hasNext() {
      return _hasNext && _pagesLeft > 0;
   }

   public final DiskAddress next() {
      BABEL_CANT_CONVERT("FilePages.cpp:19: Unsupported name \"operator=\" (not a Java identifier) in: operator=");
      _hasNext = !new PageLabel(_pack, _current).isLast();
      _pagesLeft--;
      BABEL_CANT_CONVERT("FilePages.cpp:22: A copy of DiskAddress with its implicit copy constructor (Java has none): use a const DiskAddress&, or write the copy constructor");
   }

   public void dispose() {
   }

}
