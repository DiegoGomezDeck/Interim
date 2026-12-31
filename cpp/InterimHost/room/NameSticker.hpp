#ifndef NameSticker_hpp
#define NameSticker_hpp

#include "panels/PageRect.hpp"


class NameSticker {
private:
  const PageRect _monitor;
  const double   _unit;

  double labelHeight() const;

  double labelWidth() const;

  double iconSize() const;

  double iconInset() const;

  PageRect iconAt(double middle) const;

  PageRect fingerAt(double middle) const;

public:
  explicit NameSticker(const PageRect& monitor);

  PageRect label() const;

  double textSize() const;

  PageRect place() const;

  bool hasArrows() const;

  PageRect enlargeIcon() const;

  PageRect enlargePlace() const;

  PageRect reduceIcon() const;

  PageRect reducePlace() const;

};


#endif
