#ifndef PortraitOrientation_hpp
#define PortraitOrientation_hpp

#include "PageOrientation.hpp"


class PortraitOrientation : public PageOrientation {
public:
  void arrange(EdgePanels* panels) const override;

};


#endif
