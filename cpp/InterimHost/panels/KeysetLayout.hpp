#ifndef KeysetLayout_hpp
#define KeysetLayout_hpp

#include "input/KeysetKey.hpp"
#include "panels/ButtonRowLayout.hpp"
#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"

#include <optional>


class KeysetLayout {
private:
  static constexpr double SPACING = 8;

  const ButtonRowLayout _row;

public:
  static constexpr int KEYS = 5;

  explicit KeysetLayout(const PageRect& area);

  PageRect frameOf(KeysetKey key) const;

  std::optional<KeysetKey> keyAt(const PagePoint& point) const;

};


#endif
