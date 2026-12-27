#ifndef BrowserClock_Emscripten_hpp
#define BrowserClock_Emscripten_hpp

#include "session/MillisClock.hpp"


class BrowserClock_Emscripten : public MillisClock {
public:
  double nowMillis() override;

};


#endif
