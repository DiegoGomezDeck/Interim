#ifndef ScheduledEvent_hpp
#define ScheduledEvent_hpp

#include <string>


class ScheduledEvent {
private:
  std::string     _name;
  long long       _time;
  ScheduledEvent* _next;

public:
  ScheduledEvent();

  virtual ~ScheduledEvent() {
  }

  const std::string& name() const;

  void setName(const std::string& name);

  long long time() const;

  void setTime(long long time);

  ScheduledEvent* next() const;

  void setNext(ScheduledEvent* next);

  virtual void fire(long long skew) = 0;

};


#endif
