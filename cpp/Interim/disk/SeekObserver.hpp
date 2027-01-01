#ifndef SeekObserver_hpp
#define SeekObserver_hpp

#include "disk/DiabloModel.hpp"
#include "disk/DiskUnit.hpp"


class SeekObserver {
public:
  virtual ~SeekObserver() {
  }

  virtual void seekStarted(long long cycle, DiskUnit unit, const DiabloModel& model, int from, int to) = 0;

};


#endif
