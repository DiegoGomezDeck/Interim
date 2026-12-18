#ifndef AltoKeyboardLayout_hpp
#define AltoKeyboardLayout_hpp

#include "AltoKeyCap.hpp"

#include <vector>


class AltoKeyboardLayout {
public:
  static constexpr int    ROWS    = 5;
  static constexpr double COLUMNS = 17;

  static const std::vector<AltoKeyCap>& keyCaps();

};


#endif
