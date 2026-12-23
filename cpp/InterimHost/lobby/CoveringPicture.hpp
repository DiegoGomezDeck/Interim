#ifndef CoveringPicture_hpp
#define CoveringPicture_hpp

#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"


class CoveringPicture {
public:
  static PageRect frameIn(const PageSize& area, const PageSize& picture);

};


#endif
