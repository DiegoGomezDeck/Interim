package com.consultar.altoalan.disk;

public interface DiskPack {

   void dispose();

   int cylinders();

   short read(int cylinder, int head, int sector, DiskRecord record, int word);

   void write(int cylinder, int head, int sector, DiskRecord record, int word, short value);

}
