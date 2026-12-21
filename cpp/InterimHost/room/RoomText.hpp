#ifndef RoomText_hpp
#define RoomText_hpp

#include "Room.hpp"

#include <string>


class RoomText {
private:
  static const std::string SEPARATOR;

public:
  static std::string altos(const Room& room);

  static std::string details(const Room& room);

};


#endif
