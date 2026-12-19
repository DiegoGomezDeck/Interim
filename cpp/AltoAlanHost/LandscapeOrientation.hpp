#ifndef LandscapeOrientation_hpp
#define LandscapeOrientation_hpp

#include "PageOrientation.hpp"


class LandscapeOrientation : public PageOrientation {
public:
  void arrange(EdgePanels* panels) const override;

};


#endif
