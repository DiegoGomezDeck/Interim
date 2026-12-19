#ifndef ScheduledEvent_hpp
#define ScheduledEvent_hpp


class ScheduledEvent {
private:
  long long       _time;
  ScheduledEvent* _next;

public:
  ScheduledEvent();

  virtual ~ScheduledEvent() {
  }

  long long time() const;

  void setTime(long long time);

  ScheduledEvent* next() const;

  void setNext(ScheduledEvent* next);

  virtual void fire(long long skew) = 0;

};


#endif
