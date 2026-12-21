#ifndef BottomThumbnailStrip_hpp
#define BottomThumbnailStrip_hpp

#include "room/ThumbnailStrip.hpp"


class BottomThumbnailStrip : public ThumbnailStrip {
public:
  PageRect focusAreaOf(const PageRect& page, double gap) const override;

  PageRect stripOf(const PageRect& page) const override;

};


#endif
