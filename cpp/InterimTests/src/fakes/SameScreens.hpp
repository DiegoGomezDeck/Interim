#ifndef SameScreens_hpp
#define SameScreens_hpp

#include "room/ScreenPlacement.hpp"


inline bool operator==(const ScreenPlacement& one, const ScreenPlacement& other) {
  return one.hasTheScreensOf(other);
}


#endif
