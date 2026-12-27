#include "PausedSignLayout.hpp"


PausedSignLayout::PausedSignLayout(const PageRect& uncovered, const PageSize& sign) :
  _uncovered(uncovered),
  _sign(sign)
{
}

bool PausedSignLayout::fits() const {
  return _sign.width() <= _uncovered.width() && _sign.height() <= _uncovered.height();
}

PageRect PausedSignLayout::frame() const {
  return PageRect(_uncovered.midX() - _sign.width() / 2, _uncovered.midY() - _sign.height() / 2, _sign.width(), _sign.height());
}
