#include "doctest.h"

#include "fakes/AudioSinkSpy.hpp"
#include "fakes/FocusableMachineSpy.hpp"
#include "fakes/RoomLockSpy.hpp"
#include "room/LockedRoomPointer.hpp"
#include "room/RoomFocus.hpp"


TEST_CASE("LockedRoomPointer moves the pointer of the Alto the room focuses now, with the room locked, so a host on its own thread moves no mouse while a lane steps it") {
  FocusableMachineSpy first;
  FocusableMachineSpy second;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &first, &second }, &speaker);
  RoomLockSpy         lock;
  LockedRoomPointer   pointer(&focus, &lock);
  focus.focus(1);
  pointer.moveTo(10, 20);
  CHECK(second.pointerSpy().hasMoved());
  CHECK_FALSE(first.pointerSpy().hasMoved());
  focus.focus(0);
  pointer.yieldMouse();
  CHECK(first.pointerSpy().hasYielded());
  CHECK(lock.locks() == 2);
  CHECK_FALSE(lock.isLocked());
}
