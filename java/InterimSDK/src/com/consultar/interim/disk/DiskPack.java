package com.consultar.interim.disk;

public interface DiskPack {

   void dispose();

   PackGeometry geometry();

   short read(int cylinder, int head, int sector, DiskRecord record, int word);

   void write(int cylinder, int head, int sector, DiskRecord record, int word, short value);

}
