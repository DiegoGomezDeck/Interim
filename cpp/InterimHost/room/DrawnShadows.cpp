#include "DrawnShadows.hpp"


static const double EDGE_OF_A_PIECE = 2;

std::vector<DrawnBox> DrawnShadows::of(const std::vector<DrawnBox>& boxes, double unit) {
  const std::vector<DrawnBox> pieces = piecesOf(boxes);
  std::vector<DrawnBox>       shadows;
  for (size_t piece = 0; piece < pieces.size(); piece++) {
    if (!isInsideAnother(piece, pieces)) {
      shadows.push_back(DrawnBox::shadowOf(pieces[piece].rect(), pieces[piece].corner(), BoxShadow(unit)));
    }
  }
  return shadows;
}

std::vector<DrawnBox> DrawnShadows::piecesOf(const std::vector<DrawnBox>& boxes) {
  std::vector<DrawnBox> pieces;
  for (const DrawnBox& box : boxes) {
    if (box.edge() >= EDGE_OF_A_PIECE) {
      pieces.push_back(box);
    }
  }
  return pieces;
}

bool DrawnShadows::isInsideAnother(size_t piece, const std::vector<DrawnBox>& pieces) {
  for (size_t other = 0; other < pieces.size(); other++) {
    if (other != piece && isInside(pieces[piece].rect(), pieces[other].rect())) {
      return true;
    }
  }
  return false;
}

bool DrawnShadows::isInside(const PageRect& rect, const PageRect& other) {
  return rect.minX() >= other.minX() && rect.minY() >= other.minY() && rect.maxX() <= other.maxX() && rect.maxY() <= other.maxY();
}
