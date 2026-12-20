#ifndef PrintedPagePNG_hpp
#define PrintedPagePNG_hpp

#include "dover/PrintedPage.hpp"

#include <vector>


class PrintedPagePNG {
private:
  static const int TEN_THOUSANDTHS_OF_A_METRE   = 10000;
  static const int INCH_IN_TEN_THOUSANDTHS      = 254;
  static const int HALF_INCH_IN_TEN_THOUSANDTHS = 127;

  static int pixelsPerMetre(int bitsPerInch);

public:
  static std::vector<unsigned char> encode(const PrintedPage& page);

};


#endif
