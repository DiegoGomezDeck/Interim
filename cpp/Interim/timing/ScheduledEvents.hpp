#ifndef ScheduledEvents_hpp
#define ScheduledEvents_hpp

#include "timing/ScheduledEvent.hpp"


class ScheduledEvents {
private:
  static const int CAPACITY = 48;

  ScheduledEvent* _events[CAPACITY];
  int             _count;

public:
  ScheduledEvents();

  void add(ScheduledEvent* event);

  int indexOf(const ScheduledEvent* event) const;

  ScheduledEvent* at(int index) const;

};


#endif
