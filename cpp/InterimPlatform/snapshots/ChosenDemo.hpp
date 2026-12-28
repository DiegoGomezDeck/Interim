#ifndef ChosenDemo_hpp
#define ChosenDemo_hpp

#include "Room.hpp"
#include "snapshots/RoomFile.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <string>


class ChosenDemo {
private:
  const RoomFile _file;
  const Room     _room;

public:
  ChosenDemo(const RoomFile& file, const Room& room);

  static ChosenDemo carriedBy(const RoomSnapshot& snapshot);

  ChosenDemo openedWith(const RoomSnapshot& snapshot) const;

  const RoomFile& file() const;

  const Room& room() const;

  const std::string& name() const;

};


#endif
