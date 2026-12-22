#ifndef AltoKeyboard_hpp
#define AltoKeyboard_hpp

#include "Page.hpp"

#include <string>
#include <vector>


class AltoKeyboard {
public:
  static const int KEY_HOLD_MILLIS = 100;

private:
  const Page& _page;

public:
  explicit AltoKeyboard(const Page& page);

  void type(const std::vector<std::string>& codes) const;

  void typeShifted(const std::string& code) const;

};


#endif
