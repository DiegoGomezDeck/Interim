#ifndef ScheduledEvents_hpp
#define ScheduledEvents_hpp

#include "timing/ScheduledEvent.hpp"

#include <string>


class ScheduledEvents {
private:
  static const int CAPACITY = 48;

  ScheduledEvent* _events[CAPACITY];
  int             _count;

  bool has(const std::string& name) const;

public:
  ScheduledEvents();

  void add(const std::string& name, ScheduledEvent* event);

  int count() const;

  int indexOf(const ScheduledEvent* event) const;

  ScheduledEvent* at(int index) const;

};


#endif
