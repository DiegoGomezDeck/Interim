#ifndef NameSticker_hpp
#define NameSticker_hpp

#include "panels/PageRect.hpp"


class NameSticker {
private:
  const PageRect _monitor;
  const double   _unit;

  double labelHeight() const;

public:
  explicit NameSticker(const PageRect& monitor);

  PageRect label() const;

  double textSize() const;

  PageRect place() const;

};


#endif
