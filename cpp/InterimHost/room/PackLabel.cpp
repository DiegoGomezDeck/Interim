#include "PackLabel.hpp"

#include "SharedConversions.hpp"

#include <algorithm>


PackLabel::PackLabel(const std::string& text, const PageRect& place, double letterSize) :
  _text(text),
  _place(place),
  _letterSize(letterSize)
{
}

PackLabel PackLabel::none() {
  return PackLabel("", PageRect(0, 0, 0, 0), 0);
}

double PackLabel::widthOfTheLettersOf(const std::string& text) {
  return SharedConversions::toInt(text.size()) * WIDTH_OF_A_LETTER;
}

PackLabel PackLabel::on(const PageRect& glass, const std::string& pack) {
  if (pack.empty()) {
    return none();
  }
  const double size = std::min(LARGEST, std::min(glass.height() - EDGES, (glass.width() - SIDES) / widthOfTheLettersOf(pack)));
  if (size < SMALLEST) {
    return none();
  }
  const double width  = widthOfTheLettersOf(pack) * size + SIDES;
  const double height = size + EDGES;
  return PackLabel(pack, PageRect(glass.midX() - width / 2, glass.midY() - height / 2, width, height), size);
}

bool PackLabel::isShown() const {
  return !_text.empty();
}

const std::string& PackLabel::text() const {
  return _text;
}

const PageRect& PackLabel::place() const {
  return _place;
}

double PackLabel::letterSize() const {
  return _letterSize;
}
