#ifndef SheetObserverSpy_hpp
#define SheetObserverSpy_hpp

#include "dover/SheetObserver.hpp"

#include <vector>


class SheetObserverSpy : public SheetObserver {
public:
  std::vector<long long> cycles;

  void sheetFed(long long cycle) override {
    cycles.push_back(cycle);
  }

};


#endif
