#ifndef RoomOperator_hpp
#define RoomOperator_hpp

#include "Room.hpp"
#include "running/HeadlessRoom.hpp"

#include <memory>
#include <ostream>
#include <string>
#include <vector>


class RoomOperator {
private:
  static const int SUCCESS = 0;
  static const int FAILURE = 1;

  static std::string textOf(const std::string& path);

  static Room roomOf(const std::string& path);

  static std::unique_ptr<HeadlessRoom> roomRunning(const Room& room, const std::vector<std::string>& arguments, std::ostream& out);

public:
  static int run(const std::vector<std::string>& arguments, std::ostream& out, std::ostream& err);

};


#endif
