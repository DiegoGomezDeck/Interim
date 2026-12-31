#ifndef SeekObserverSpy_hpp
#define SeekObserverSpy_hpp

#include "disk/SeekObserver.hpp"

#include <vector>


struct SeenSeek {
  long long cycle;
  DiskUnit  unit;
  int       from;
  int       to;

  bool operator==(const SeenSeek& other) const {
    return cycle == other.cycle && unit == other.unit && from == other.from && to == other.to;
  }
};

class SeekObserverSpy : public SeekObserver {
public:
  std::vector<SeenSeek> seeks;

  void seekStarted(long long cycle, DiskUnit unit, int from, int to) override {
    seeks.push_back({cycle, unit, from, to});
  }

};


#endif
