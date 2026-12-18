#ifndef CycleClock_hpp
#define CycleClock_hpp


class CycleClock {
public:
  virtual ~CycleClock() {
  }

  virtual long long cycles() const = 0;

};


#endif
