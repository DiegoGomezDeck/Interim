#ifndef DiabloModel_hpp
#define DiabloModel_hpp


class DiabloModel {
public:
  virtual ~DiabloModel() {
  }

  virtual long long sectorNanoseconds() const = 0;

  virtual long long wordNanoseconds() const = 0;

  virtual int wordTimes() const = 0;

  virtual int cylinders() const = 0;

};


#endif
