#ifndef MouseButtonListenerSpy_hpp
#define MouseButtonListenerSpy_hpp

#include "panels/MouseButtonListener.hpp"

#include <string>
#include <vector>


class MouseButtonListenerSpy : public MouseButtonListener {
private:
  std::vector<std::string> _events;

  static std::string nameOf(MouseButton button) {
    switch (button) {
      case MouseButton::RED:
        return "RED";
      case MouseButton::YELLOW:
        return "YELLOW";
      case MouseButton::BLUE:
        return "BLUE";
    }
    return "";
  }

public:
  MouseButtonListenerSpy() :
    _events()
  {
  }

  void mouseButtonDown(MouseButton button) override {
    _events.push_back(nameOf(button) + " down");
  }

  void mouseButtonUp(MouseButton button) override {
    _events.push_back(nameOf(button) + " up");
  }

  const std::vector<std::string>& events() const {
    return _events;
  }

};


#endif
