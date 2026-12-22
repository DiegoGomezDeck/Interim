#ifndef RoomLane_hpp
#define RoomLane_hpp

#include <vector>


class RoomLane {
private:
  std::vector<int> _machines;
  bool             _onTheRoomCable;

public:
  RoomLane(int machine, bool onTheRoomCable);

  void add(int machine);

  int size() const;

  int machine(int index) const;

  bool isOnTheRoomCable() const;

};


#endif
