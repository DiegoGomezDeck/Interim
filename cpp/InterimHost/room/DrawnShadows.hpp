#ifndef DrawnShadows_hpp
#define DrawnShadows_hpp

#include "room/DrawnBox.hpp"

#include <vector>


class DrawnShadows {
private:
  static bool isInside(const PageRect& rect, const PageRect& other);

  static bool isInsideAnother(const DrawnBox& piece, const std::vector<DrawnBox>& pieces);

  static bool isAPiece(const DrawnBox& box);

  static bool hasItsOwnShadow(size_t box, const std::vector<DrawnBox>& boxes);

  static std::vector<DrawnBox> piecesOf(const std::vector<DrawnBox>& boxes);

public:
  static std::vector<DrawnBox> of(const std::vector<DrawnBox>& boxes, double unit);

};


#endif
