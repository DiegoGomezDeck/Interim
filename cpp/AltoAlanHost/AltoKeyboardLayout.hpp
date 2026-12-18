#ifndef AltoKeyboardLayout_hpp
#define AltoKeyboardLayout_hpp

#include "AltoKeyCap.hpp"
#include "PageRect.hpp"

#include <vector>


class AltoKeyboardLayout {
private:
  static constexpr double SPACING = 4;

  const PageRect _area;

  static const AltoKeyCap& keyCapOf(AltoKey key);

  double keyWidth() const;

  double rowHeight() const;

public:
  static constexpr int    ROWS    = 5;
  static constexpr double COLUMNS = 17;

  explicit AltoKeyboardLayout(const PageRect& area);

  static const std::vector<AltoKeyCap>& keyCaps();

  PageRect frameOf(AltoKey key) const;

};


#endif
