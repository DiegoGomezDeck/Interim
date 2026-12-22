#ifndef WebRooms_hpp
#define WebRooms_hpp

#include "Room.hpp"

#include <string>


class WebRooms {
public:
  static Room room(const std::string& file);

};


#endif
