#ifndef ROSLineSync_hpp
#define ROSLineSync_hpp

#include "timing/ScheduledEvent.hpp"

class TTLROSAdapter;


class ROSLineSync : public ScheduledEvent {
private:
  TTLROSAdapter* _adapter;

public:
  ROSLineSync();

  void connect(TTLROSAdapter* adapter);

  void fire(long long skew);

};


#endif
