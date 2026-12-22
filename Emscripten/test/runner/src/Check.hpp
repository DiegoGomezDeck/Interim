#ifndef Check_hpp
#define Check_hpp

#include "Report.hpp"


class Check {
public:
  virtual ~Check() = default;

  virtual void run(Report& report) = 0;

};


#endif
