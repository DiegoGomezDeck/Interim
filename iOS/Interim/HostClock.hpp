#ifndef HostClock_hpp
#define HostClock_hpp


class HostClock {
public:
  virtual ~HostClock() {
  }

  virtual double nowMillis() = 0;

};


#endif
