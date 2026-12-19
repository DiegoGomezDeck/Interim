#ifndef PageOrientation_hpp
#define PageOrientation_hpp

#include "EdgePanels.hpp"
#include "PageSize.hpp"


class PageOrientation {
public:
  static const PageOrientation& of(const PageSize& page);

  virtual ~PageOrientation() {
  }

  virtual void arrange(EdgePanels* panels) const = 0;

};


#endif
