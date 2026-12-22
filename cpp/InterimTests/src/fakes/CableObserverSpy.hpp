#ifndef CableObserverSpy_hpp
#define CableObserverSpy_hpp

#include "network/CableObserver.hpp"

#include <string>
#include <vector>


class CableObserverSpy : public CableObserver {
private:
  std::vector<std::string> _unreached;

public:
  const std::vector<std::string>& unreached() const {
    return _unreached;
  }

  void couldNotSendTo(const std::string& destination) override {
    _unreached.push_back(destination);
  }
};


#endif
