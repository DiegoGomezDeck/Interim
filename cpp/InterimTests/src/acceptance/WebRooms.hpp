#ifndef WebRooms_hpp
#define WebRooms_hpp

#include "Room.hpp"
#include "RoomMachine.hpp"

#include <string>


class WebRooms {
public:
  static Room room(const std::string& file);

  static Room twoStationsOnTheCable(const std::string& file);

  static std::string typedBy(const RoomMachine& machine, const std::string& label);

};


#endif
