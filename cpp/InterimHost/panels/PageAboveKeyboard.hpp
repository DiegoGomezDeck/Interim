#ifndef PageAboveKeyboard_hpp
#define PageAboveKeyboard_hpp

#include "panels/PageRect.hpp"


class PageAboveKeyboard {
private:
  static constexpr double SMALLEST_SHARE_OF_PAGE = 0.4;
  static constexpr double SMALLEST_HEIGHT        = 250;

public:
  static PageRect of(const PageRect& page, const PageRect& free);

};


#endif
