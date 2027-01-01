#ifndef UtilityPortDevice_hpp
#define UtilityPortDevice_hpp


class UtilityPortDevice {
public:
  static const unsigned short UNDRIVEN = 0177777;

  virtual ~UtilityPortDevice() {
  }

  virtual void outputLatched(long long cycle, unsigned short word) = 0;

  virtual unsigned short inputLines(long long cycle) const = 0;

};


#endif
