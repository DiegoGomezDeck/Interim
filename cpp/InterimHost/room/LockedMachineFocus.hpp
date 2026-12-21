#ifndef LockedMachineFocus_hpp
#define LockedMachineFocus_hpp

#include "room/MachineFocus.hpp"
#include "room/RoomLock.hpp"


class LockedMachineFocus : public MachineFocus {
private:
  MachineFocus* const _focus;
  RoomLock* const     _lock;

public:
  LockedMachineFocus(MachineFocus* focus, RoomLock* lock);

  void focus(int machine) override;

  void overview() override;

};


#endif
