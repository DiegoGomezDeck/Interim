#ifndef LargeAlto_hpp
#define LargeAlto_hpp

#include "room/RoomStage.hpp"
#include "room/RoomStop.hpp"


class LargeAlto {
public:
  static void show(int machine, RoomStage* stage) {
    const PageRect frame = stage->placement().frameOf(machine);
    while (stage->stop() != RoomStop::ALONE) {
      stage->spread(PagePoint(frame.midX(), frame.midY()));
    }
    stage->pinch();
  }

};


#endif
