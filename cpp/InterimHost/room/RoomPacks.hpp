#ifndef RoomPacks_hpp
#define RoomPacks_hpp

#include "Room.hpp"
#include "disk/DiskUnit.hpp"
#include "room/RoomWiring.hpp"

#include <string>
#include <vector>


class RoomPacks {
private:
  const Room               _room;
  std::vector<std::string> _drives0;
  std::vector<std::string> _drives1;

public:
  explicit RoomPacks(const Room& room);

  void change(int machine, DiskUnit unit, const std::string& pack);

  RoomWiring wiring() const;

};


#endif
