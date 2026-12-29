#ifndef RoomSchematicObject_Emscripten_hpp
#define RoomSchematicObject_Emscripten_hpp

#include "room/RoomSchematic.hpp"

#include <emscripten/val.h>

#include <vector>


class RoomSchematicObject_Emscripten {
private:
  static emscripten::val rects(const std::vector<PageRect>& rects);

  static emscripten::val devices(const std::vector<PlacedDevice>& devices);

  static emscripten::val icon(DeviceKind kind);

public:
  static emscripten::val of(const RoomSchematic& schematic);

};


#endif
