#ifndef RoomLane_hpp
#define RoomLane_hpp

#include <vector>


class RoomLane {
private:
  std::vector<int> _machines;

public:
  explicit RoomLane(int machine);

  void add(int machine);

  int size() const;

  int machine(int index) const;

};


#endif
