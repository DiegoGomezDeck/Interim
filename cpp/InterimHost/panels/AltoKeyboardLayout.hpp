#ifndef AltoKeyboardLayout_hpp
#define AltoKeyboardLayout_hpp

#include "panels/AltoKeyCap.hpp"
#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"

#include <optional>
#include <vector>


class AltoKeyboardLayout {
private:
  static constexpr double SPACING = 4;

  const PageRect _area;

  static const AltoKeyCap& keyCapOf(AltoKey key);

  double rowHeight() const;

  PageRect frameOf(const AltoKeyCap& keyCap) const;

  PageRect frameAt(int row, double column, double width) const;

public:
  static constexpr int    ROWS    = 5;
  static constexpr double COLUMNS = 52.0 / 3;

  explicit AltoKeyboardLayout(const PageRect& area);

  double keyWidth() const;

  static const std::vector<AltoKeyCap>& keyCaps();

  static const std::vector<AltoKey>& abortChord();

  PageRect frameOf(AltoKey key) const;

  PageRect abortFrame() const;

  std::optional<AltoKey> keyAt(const PagePoint& point) const;

  std::vector<AltoKey> keysAt(const PagePoint& point) const;

};


#endif
