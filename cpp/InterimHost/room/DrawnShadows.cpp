#include "DrawnShadows.hpp"


static const double EDGE_OF_A_PIECE = 2;

std::vector<DrawnBox> DrawnShadows::of(const std::vector<DrawnBox>& boxes, double unit) {
  const std::vector<DrawnBox> pieces = piecesOf(boxes);
  std::vector<DrawnBox>       shadows;
  for (size_t box = 0; box < boxes.size(); box++) {
    if (isAPiece(boxes[box]) && !hasItsOwnShadow(box, boxes) && !isInsideAnother(boxes[box], pieces)) {
      shadows.push_back(DrawnBox::shadowOf(boxes[box].rect(), boxes[box].corner(), BoxShadow(unit)));
    }
  }
  return shadows;
}

bool DrawnShadows::isAPiece(const DrawnBox& box) {
  return box.edge() >= EDGE_OF_A_PIECE;
}

bool DrawnShadows::hasItsOwnShadow(size_t box, const std::vector<DrawnBox>& boxes) {
  return box > 0 && boxes[box - 1].isAShadow() && boxes[box - 1].rect() == boxes[box].rect();
}

std::vector<DrawnBox> DrawnShadows::piecesOf(const std::vector<DrawnBox>& boxes) {
  std::vector<DrawnBox> pieces;
  for (const DrawnBox& box : boxes) {
    if (isAPiece(box)) {
      pieces.push_back(box);
    }
  }
  return pieces;
}

bool DrawnShadows::isInsideAnother(const DrawnBox& piece, const std::vector<DrawnBox>& pieces) {
  for (const DrawnBox& other : pieces) {
    if (!(other.rect() == piece.rect()) && isInside(piece.rect(), other.rect())) {
      return true;
    }
  }
  return false;
}

bool DrawnShadows::isInside(const PageRect& rect, const PageRect& other) {
  return rect.minX() >= other.minX() && rect.minY() >= other.minY() && rect.maxX() <= other.maxX() && rect.maxY() <= other.maxY();
}
