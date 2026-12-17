#ifndef SteadyClock_hpp
#define SteadyClock_hpp

#include "progress/Clock.hpp"


class SteadyClock : public Clock {
public:
  double seconds() const override;
};


#endif
