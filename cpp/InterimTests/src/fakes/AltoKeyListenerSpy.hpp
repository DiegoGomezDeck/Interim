#ifndef AltoKeyListenerSpy_hpp
#define AltoKeyListenerSpy_hpp

#include "panels/AltoKeyListener.hpp"

#include <vector>


struct AltoKeyEvent {
  AltoKey key;
  bool    isDown;

  static AltoKeyEvent down(AltoKey key) {
    return AltoKeyEvent{ key, true };
  }

  static AltoKeyEvent up(AltoKey key) {
    return AltoKeyEvent{ key, false };
  }

  bool operator==(const AltoKeyEvent& other) const {
    return key == other.key && isDown == other.isDown;
  }

};

class AltoKeyListenerSpy : public AltoKeyListener {
private:
  std::vector<AltoKeyEvent> _events;

public:
  AltoKeyListenerSpy() :
    _events()
  {
  }

  void altoKeyDown(AltoKey key) override {
    _events.push_back(AltoKeyEvent::down(key));
  }

  void altoKeyUp(AltoKey key) override {
    _events.push_back(AltoKeyEvent::up(key));
  }

  const std::vector<AltoKeyEvent>& events() const {
    return _events;
  }

};


#endif
