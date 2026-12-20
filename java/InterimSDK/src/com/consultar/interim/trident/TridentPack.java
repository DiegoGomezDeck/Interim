package com.consultar.interim.trident;

import com.consultar.interim.disk.DiskRecord;

public interface TridentPack {

   void dispose();

   TridentGeometry geometry();

   short read(int cylinder, int head, int sector, DiskRecord record, int word);

   void write(int cylinder, int head, int sector, DiskRecord record, int word, short value);

}
