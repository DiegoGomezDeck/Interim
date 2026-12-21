#ifndef LockedRoomPointer_hpp
#define LockedRoomPointer_hpp

#include "input/Pointer.hpp"
#include "room/RoomFocus.hpp"
#include "room/RoomLock.hpp"


class LockedRoomPointer : public Pointer {
private:
  RoomFocus* const _focus;
  RoomLock* const  _lock;

public:
  LockedRoomPointer(RoomFocus* focus, RoomLock* lock);

  void moveTo(int x, int y) override;

  void yieldMouse() override;

};


#endif
