#ifndef RunRoom_hpp
#define RunRoom_hpp

#include "Room.hpp"
#include "Run.hpp"
#include "RunFolder.hpp"


class RunRoom {
public:
  static Room of(const RunFolder* folder, const Run& run);

};


#endif
