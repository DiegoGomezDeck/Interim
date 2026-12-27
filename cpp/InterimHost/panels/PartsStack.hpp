#ifndef PartsStack_hpp
#define PartsStack_hpp

#include "panels/PageRect.hpp"
#include "panels/PanelPart.hpp"

#include <cstddef>
#include <vector>


class PartsStack {
private:
  const double                 _width;
  const std::vector<PanelPart> _parts;

  double topOf(size_t part) const;

public:
  static constexpr double GAP = 8;

  PartsStack(double width, const std::vector<PanelPart>& parts);

  PageRect frame(size_t part) const;

  double height() const;

};


#endif
