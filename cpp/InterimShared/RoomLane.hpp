#ifndef RoomLane_hpp
#define RoomLane_hpp

#include <vector>


class RoomLane {
private:
  std::vector<int> _machines;
  bool             _onTheRoomCable;

  RoomLane(const std::vector<int>& machines, bool onTheRoomCable);

public:
  RoomLane(int machine, bool onTheRoomCable);

  RoomLane with(int machine) const;

  int size() const;

  int machine(int index) const;

  bool isOnTheRoomCable() const;

};


#endif
