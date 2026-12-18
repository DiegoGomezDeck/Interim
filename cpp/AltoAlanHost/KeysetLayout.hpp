#ifndef KeysetLayout_hpp
#define KeysetLayout_hpp

#include "PagePoint.hpp"
#include "PageRect.hpp"
#include "input/KeysetKey.hpp"

#include <optional>


class KeysetLayout {
private:
  static constexpr double SPACING = 8;
  static constexpr int    KEYS    = 5;

  const PageRect _area;

  double keyWidth() const;

public:
  explicit KeysetLayout(const PageRect& area);

  PageRect frameOf(KeysetKey key) const;

  std::optional<KeysetKey> keyAt(const PagePoint& point) const;

};


#endif
