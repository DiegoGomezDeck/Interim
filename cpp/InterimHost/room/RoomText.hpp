#ifndef RoomText_hpp
#define RoomText_hpp

#include "Room.hpp"

#include <string>


class RoomText {
public:
  static std::string altos(const Room& room);

  static std::string help(const Room& room);

};


#endif
