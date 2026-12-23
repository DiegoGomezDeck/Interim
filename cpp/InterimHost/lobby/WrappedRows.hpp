#ifndef WrappedRows_hpp
#define WrappedRows_hpp

#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"

#include <vector>


class WrappedRows {
private:
  static constexpr double GAP = 6;

  const double          _width;
  std::vector<PageRect> _frames;
  double                _rowTop;
  double                _rowHeight;
  size_t                _rowStart;

  double leftForNext() const;

  void place(const PageSize& size);

  void startRow();

  void centerRow();

public:
  WrappedRows(double width, const std::vector<PageSize>& sizes);

  PageRect frameOf(int index) const;

  double height() const;

};


#endif
