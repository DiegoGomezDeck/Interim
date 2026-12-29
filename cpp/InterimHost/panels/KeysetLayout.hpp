#ifndef KeysetLayout_hpp
#define KeysetLayout_hpp

#include "input/KeysetKey.hpp"
#include "panels/ButtonRowLayout.hpp"
#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"

#include <optional>


class KeysetLayout {
private:
  static constexpr double SPACING           = 8;
  static constexpr double CLOSE_SIZE        = 44;
  static constexpr double WIDE_FOR_ITS_KEYS = 2;

  const PageRect        _area;
  const ButtonRowLayout _row;

  static bool isWide(const PageRect& area);

  static PageRect besideTheCloseButton(const PageRect& area);

  static PageRect underTheCloseButton(const PageRect& area);

public:
  static constexpr int KEYS = 5;

  explicit KeysetLayout(const PageRect& area);

  PageRect closeFrame() const;

  PageRect frameOf(KeysetKey key) const;

  std::optional<KeysetKey> keyAt(const PagePoint& point) const;

};


#endif
