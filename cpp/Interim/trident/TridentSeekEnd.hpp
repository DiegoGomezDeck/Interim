#ifndef TridentSeekEnd_hpp
#define TridentSeekEnd_hpp

#include "timing/ScheduledEvent.hpp"

class TridentDrive;


class TridentSeekEnd : public ScheduledEvent {
private:
  TridentDrive* _drive;

public:
  TridentSeekEnd();

  void connect(TridentDrive* drive);

  void fire(long long skew);

};


#endif
