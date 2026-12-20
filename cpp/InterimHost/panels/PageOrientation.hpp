#ifndef PageOrientation_hpp
#define PageOrientation_hpp

#include "panels/EdgePanels.hpp"
#include "panels/PageSize.hpp"


class PageOrientation {
public:
  static const PageOrientation& of(const PageSize& page);

  virtual ~PageOrientation() {
  }

  virtual void arrange(EdgePanels* panels) const = 0;

};


#endif
