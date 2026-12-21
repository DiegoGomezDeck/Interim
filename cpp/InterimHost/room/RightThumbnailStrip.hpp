#ifndef RightThumbnailStrip_hpp
#define RightThumbnailStrip_hpp

#include "room/ThumbnailStrip.hpp"


class RightThumbnailStrip : public ThumbnailStrip {
public:
  PageRect focusAreaOf(const PageRect& page, double gap) const override;

  PageRect stripOf(const PageRect& page) const override;

};


#endif
