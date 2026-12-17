#ifndef Clock_hpp
#define Clock_hpp


class Clock {
public:
  virtual ~Clock() = default;

  virtual double seconds() const = 0;
};


#endif
