#ifndef DrawnShadows_hpp
#define DrawnShadows_hpp

#include "room/DrawnBox.hpp"

#include <vector>


class DrawnShadows {
private:
  static bool isInside(const PageRect& rect, const PageRect& other);

  static bool isInsideAnother(size_t piece, const std::vector<DrawnBox>& pieces);

  static std::vector<DrawnBox> piecesOf(const std::vector<DrawnBox>& boxes);

public:
  static std::vector<DrawnBox> of(const std::vector<DrawnBox>& boxes, double unit);

};


#endif
