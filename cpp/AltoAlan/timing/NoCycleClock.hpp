#ifndef NoCycleClock_hpp
#define NoCycleClock_hpp

#include "timing/CycleClock.hpp"


class NoCycleClock : public CycleClock {
public:
  long long cycles() const;

};


#endif
