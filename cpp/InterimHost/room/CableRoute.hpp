#ifndef CableRoute_hpp
#define CableRoute_hpp

#include "panels/PageRect.hpp"

#include <vector>


class CableRoute {
private:
  const std::vector<PageRect> _rows;
  const PageRect              _around;
  const bool                  _isJoinedFirstAtTheLeft;

  size_t last() const;

  bool isJoinedAtTheLeft(size_t upper) const;

  bool isJoined(size_t row, bool atTheLeft) const;

  PageRect along(size_t row) const;

  PageRect downFrom(size_t upper) const;

public:
  CableRoute(const std::vector<PageRect>& rows, const PageRect& around, bool isJoinedFirstAtTheLeft);

  std::vector<PageRect> pieces() const;

  std::vector<PageRect> terminators(double side) const;

};


#endif
