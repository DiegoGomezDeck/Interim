#ifndef UtilityPortDevice_hpp
#define UtilityPortDevice_hpp


class UtilityPortDevice {
public:
  virtual ~UtilityPortDevice() {
  }

  virtual void outputLatched(long long cycle, unsigned short word) = 0;

};


#endif
