#ifndef NoRoomLock_hpp
#define NoRoomLock_hpp

#include "room/RoomLock.hpp"


class NoRoomLock : public RoomLock {
public:
  void lock() override;

  void unlock() override;

};


#endif
