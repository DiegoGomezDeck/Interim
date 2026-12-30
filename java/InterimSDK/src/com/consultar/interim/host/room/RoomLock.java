package com.consultar.interim.host.room;

public interface RoomLock {

   void dispose();

   void lock();

   void unlock();

}
