#ifndef MillisClock_hpp
#define MillisClock_hpp


class MillisClock {
public:
  virtual ~MillisClock() {
  }

  virtual double nowMillis() = 0;

};


#endif
