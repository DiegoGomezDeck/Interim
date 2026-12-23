#ifndef AltoStatus_hpp
#define AltoStatus_hpp

#include "session/Speed.hpp"

#include <string>


class AltoStatus {
private:
  std::string _text;
  bool        _isWarning;
  bool        _isHalted;

public:
  AltoStatus();

  void showPower(bool on);

  void showSpeed(const Speed& speed);

  void showHalt(const std::string& reason, long long cycles);

  const std::string& text() const;

  bool isWarning() const;

};


#endif
