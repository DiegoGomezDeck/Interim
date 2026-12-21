#ifndef RoomMachine_hpp
#define RoomMachine_hpp

#include "Run.hpp"

#include <string>


class RoomMachine {
private:
  const std::string _label;
  const Run         _run;

public:
  RoomMachine(const std::string& label, const Run& run);

  const std::string& label() const;

  const Run& run() const;

};


#endif
