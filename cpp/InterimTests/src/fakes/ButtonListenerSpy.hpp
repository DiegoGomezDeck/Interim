#ifndef ButtonListenerSpy_hpp
#define ButtonListenerSpy_hpp

#include "panels/ButtonListener.hpp"

#include <string>
#include <vector>


class ButtonListenerSpy : public ButtonListener {
private:
  std::vector<std::string> _events;

public:
  ButtonListenerSpy() :
    _events()
  {
  }

  void buttonDown(int button) override {
    _events.push_back(std::to_string(button) + " down");
  }

  void buttonUp(int button) override {
    _events.push_back(std::to_string(button) + " up");
  }

  const std::vector<std::string>& events() const {
    return _events;
  }

};


#endif
