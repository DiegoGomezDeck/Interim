#ifndef NoThumbnailStrip_hpp
#define NoThumbnailStrip_hpp

#include "room/ThumbnailStrip.hpp"


class NoThumbnailStrip : public ThumbnailStrip {
public:
  PageRect focusAreaOf(const PageRect& page, double gap) const override;

  PageRect stripOf(const PageRect& page) const override;

};


#endif
