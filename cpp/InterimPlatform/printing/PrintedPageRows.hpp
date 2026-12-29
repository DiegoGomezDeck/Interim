#ifndef PrintedPageRows_hpp
#define PrintedPageRows_hpp

#include "dover/PrintedPage.hpp"
#include "printing/SheetPixels.hpp"

#include <vector>


class PrintedPageRows {
public:
  static const int WIDTH     = SheetPixels::WIDTH;
  static const int HEIGHT    = SheetPixels::HEIGHT;
  static const int ROW_BYTES = SheetPixels::ROW_BYTES;

  static std::vector<unsigned char> of(const PrintedPage& page);

};


#endif
