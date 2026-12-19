package com.consultar.interim.filesystem;

import com.consultar.interim.disk.DiskPack;

public class AltoFileSystem {

   private DiskPack _pack;

   public AltoFileSystem(DiskPack pack) {
      _pack = pack;
   }

   public final SysDir files() {
      return new SysDir(_pack);
   }

   public void dispose() {
   }

}
