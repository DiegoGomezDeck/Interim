#ifndef RoomText_hpp
#define RoomText_hpp

#include "Room.hpp"

#include <string>
#include <vector>


class RoomText {
public:
  static std::string altos(const Room& room);

  static std::vector<std::string> details(const Room& room);

  static std::string help(const Room& room);

};


#endif
