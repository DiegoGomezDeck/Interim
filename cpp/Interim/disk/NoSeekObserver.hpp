#ifndef NoSeekObserver_hpp
#define NoSeekObserver_hpp

#include "disk/SeekObserver.hpp"


class NoSeekObserver : public SeekObserver {
public:
  void seekStarted(long long cycle, DiskUnit unit, const DiabloModel& model, int from, int to) override;

};


#endif
