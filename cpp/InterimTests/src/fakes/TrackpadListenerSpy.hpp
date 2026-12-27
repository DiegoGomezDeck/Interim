#ifndef TrackpadListenerSpy_hpp
#define TrackpadListenerSpy_hpp

#include "input/TrackpadListener.hpp"

#include <string>
#include <vector>


class TrackpadListenerSpy : public TrackpadListener {
private:
  std::vector<std::string> _events;

public:
  TrackpadListenerSpy() :
    _events()
  {
  }

  void trackpadMoved(int dx, int dy) override {
    _events.push_back("moved " + std::to_string(dx) + " " + std::to_string(dy));
  }

  void trackpadTapped(int fingers) override {
    _events.push_back("tapped with " + std::to_string(fingers));
  }

  const std::vector<std::string>& events() const {
    return _events;
  }

};


#endif
