#ifndef KeysetListenerSpy_hpp
#define KeysetListenerSpy_hpp

#include "panels/KeysetListener.hpp"

#include <string>
#include <vector>


class KeysetListenerSpy : public KeysetListener {
private:
  std::vector<std::string> _events;

  static std::string nameOf(KeysetKey key) {
    return "KEY_" + std::to_string((int) key);
  }

public:
  KeysetListenerSpy() :
    _events()
  {
  }

  void keysetKeyDown(KeysetKey key) override {
    _events.push_back(nameOf(key) + " down");
  }

  void keysetKeyUp(KeysetKey key) override {
    _events.push_back(nameOf(key) + " up");
  }

  const std::vector<std::string>& events() const {
    return _events;
  }

};


#endif
