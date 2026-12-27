#include "PartsStack.hpp"


PartsStack::PartsStack(double width, const std::vector<PanelPart>& parts) :
  _width(width),
  _parts(parts)
{
}

double PartsStack::topOf(size_t part) const {
  return part == 0 ? 0 : frame(part - 1).maxY() + GAP;
}

PageRect PartsStack::frame(size_t part) const {
  return PageRect(0, topOf(part), _width, _parts.at(part).height());
}

double PartsStack::height() const {
  return _parts.empty() ? 0 : frame(_parts.size() - 1).maxY();
}
