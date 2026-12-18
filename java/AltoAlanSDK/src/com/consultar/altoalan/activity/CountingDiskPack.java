package com.consultar.altoalan.activity;

import com.consultar.altoalan.disk.DiskPack;
import com.consultar.altoalan.disk.DiskRecord;

public class CountingDiskPack implements DiskPack {

   private final DiskPack     _pack;
   private final DiskActivity _activity;

   public CountingDiskPack(DiskPack pack, DiskActivity activity) {
      _pack     = pack;
      _activity = activity;
   }

   @Override
   public int cylinders() {
      return _pack.cylinders();
   }

   @Override
   public short read(int cylinder, int head, int sector, DiskRecord record, int word) {
      _activity.readWord(cylinder, head, sector);
      return _pack.read(cylinder, head, sector, record, word);
   }

   @Override
   public void write(int cylinder, int head, int sector, DiskRecord record, int word, short value) {
      _pack.write(cylinder, head, sector, record, word, value);
      _activity.wroteWord(cylinder, head, sector);
   }

   public void dispose() {
   }

}
