#ifndef KeyboardReadObserverSpy_hpp
#define KeyboardReadObserverSpy_hpp

#include "input/KeyboardReadObserver.hpp"

#include <vector>


class KeyboardReadObserverSpy : public KeyboardReadObserver {
private:
  std::vector<int> _wordsRead;

public:
  KeyboardReadObserverSpy() :
  _wordsRead()
  {
  }

  const std::vector<int>& wordsRead() const {
    return _wordsRead;
  }

  void keyboardWordRead(int word) override {
    _wordsRead.push_back(word);
  }
};


#endif
